#include "Game_Object_Manager.h"
#include<queue>
#include<algorithm>


namespace game {
    class GameObjectContainer final {
    public:
        void clear() noexcept {
            objects_.clear();
            creation_.clear();
            hit_.clear();
            waitDelete_.clear();

            creation_.shrink_to_fit();
            hit_.shrink_to_fit();
            waitDelete_.shrink_to_fit();
        }
        void registerCreation(std::function<std::unique_ptr<Game_Object>()> f, const UINT64 h) noexcept {
            creation_.emplace_back(h, std::move(f));
        }

    public:
        std::vector<std::pair<UINT64, std::function<std::unique_ptr<Game_Object>()>>> creation_{};  /// 生成関数
        std::vector<UINT64>                                                          hit_{};       /// 衝突判定オブジェクトハンドル

        std::vector<std::unique_ptr<Game_Object>> objects_{};      /// オブジェクト本体コンテナ
        std::unordered_map<UINT64, UINT>         objectIndex_{};  /// オブジェクトインデックスコンテナ
        std::queue<UINT>                         freeIndex_{};    /// 空きインデックス

        std::vector<std::pair<std::unique_ptr<Game_Object>, UINT>> waitDelete_{};    /// 削除オブジェクト
        std::vector<UINT64>                                       deleteHandle_{};  /// 削除オブジェクトハンドル

    };

    GameObjectContainer container_{};

    void Game_Object_Manager::Update() noexcept {
        if (!container_.creation_.empty()) {
            for (auto& create : container_.creation_) {
                auto p = create.second();
                p->setHandle(create.first);
                p->Initialize();

                auto index = container_.objects_.size();
                if (!container_.freeIndex_.empty()) {
                    index = container_.freeIndex_.front();
                    container_.freeIndex_.pop();
                }
                else {
                    container_.objects_.emplace_back();
                }

                container_.objects_[index] = std::move(p);
                container_.objectIndex_.emplace(create.first, static_cast<UINT>(index));
            }
            container_.creation_.clear();
        }

        for (auto& obj : container_.objects_) {
            if (!obj) {
                continue;
            }
            obj->Update();
        }
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	管理オブジェクトの後更新
     */
    void Game_Object_Manager::postUpdate() noexcept {
        // 衝突判定処理
        if (!container_.hit_.empty()) {
            for (auto handle : container_.hit_) {
                auto obj = gameObject(handle);
                if (!obj) {
                    continue;
                }
                auto myPos = obj.value()->world().r[3];

                for (auto& target : container_.objects_) {
                    if (!target ||
                        target->handle() == handle ||
                        target->typeId() != obj.value()->hittargetTypeId()) {
                        continue;
                    }
                    auto hitRadius = obj.value()->radius() + target->radius();
                    auto targetPos = target->world().r[3];
                    auto distance = DirectX::XMVectorGetX(DirectX::XMVector3Length(DirectX::XMVectorSubtract(myPos, targetPos)));
                    if (distance < hitRadius) {
                        obj.value()->OnHit();
                        target->OnHit();
                    }
                }
            }
            container_.hit_.clear();
        }

        registerWaitDelete();

        // オブジェクト削除処理
        if (!container_.waitDelete_.empty()) {
            for (auto d = container_.waitDelete_.begin(); d != container_.waitDelete_.end();) {
                if ((d->second--) > 0) {
                    ++d;
                    continue;
                }
                d = container_.waitDelete_.erase(d);
            }
        }
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	管理オブジェクトの描画
     */
    void Game_Object_Manager::draw(const Command_List& commandList) noexcept {
        constexpr UINT objectShaderSlot_ = 1;  // オブジェクト用シェーダースロット

        // 半透明の描画順を維持する為 objects_ を handle の値（作られた順）でソートしたオブジェクトの配列を作成する
        // カメラが動かない and 必ず弾が奥へ飛んでいく前提の簡易実装
        // 毎フレームコンテナ作り直しなので負荷は高い、本来は何かしらの工夫が必要
        std::vector<Game_Object*> drawObjects{};
        for (auto& obj : container_.objects_) {
            if (!obj) {
                continue;
            }

            drawObjects.emplace_back(obj.get());
        }
        std::sort(drawObjects.begin(), drawObjects.end(),
            [](const Game_Object* a, const Game_Object* b) {
                return a->handle() < b->handle();
            });

        for (auto& obj : drawObjects) {
            obj->updateDrawBuffer();
            obj->setDrawCommand(commandList, objectShaderSlot_);
        }
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	管理オブジェクトのクリア
     */
    void Game_Object_Manager::clear() noexcept {
        container_.clear();
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	オブジェクト取得
     * @param	handle	オブジェクトハンドル
     * @return	オブジェクトのポインタ(存在しない場合はnullopt)
     */
    [[nodiscard]] std::optional<Game_Object*> Game_Object_Manager::gameObject(UINT64 handle) noexcept {
        auto it = container_.objectIndex_.find(handle);
        if (it == container_.objectIndex_.end()) {
            auto find = std::find_if(container_.creation_.begin(), container_.creation_.end(),
                [handle](const auto& pair) { return pair.first == handle; });

            if (find == container_.creation_.end()) {
                return std::nullopt;
            }
        }

        return container_.objects_[it->second].get();
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	衝突判定オブジェクトを登録
     * @param	handle	衝突オブジェクトハンドル
     */
    void Game_Object_Manager::registerHit(UINT64 handle) noexcept {
        container_.hit_.emplace_back(handle);
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	オブジェクト削除登録
     * @param	handle	削除オブジェクトハンドル
     */
    void Game_Object_Manager::registerDelete(UINT64 handle) noexcept {
        if (std::find(container_.deleteHandle_.begin(), container_.deleteHandle_.end(), handle) != container_.deleteHandle_.end()) {
            return;
        }
        container_.deleteHandle_.emplace_back(handle);
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief	オブジェクト生成関数を登録する
     * @param	create	生成関数
     * @param	handle	オブジェクトハンドル
     */
    void Game_Object_Manager::registerCreation(std::function<std::unique_ptr<Game_Object>()> create, const UINT64 handle) noexcept {
        container_.registerCreation(std::move(create), handle);
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief 登録済みの削除オブジェクトを削除待ちリストに反映する
     */
    void Game_Object_Manager::registerWaitDelete() noexcept {
        if (container_.deleteHandle_.empty()) {
            return;
        }

        for (auto handle : container_.deleteHandle_) {
            auto it = container_.objectIndex_.find(handle);
            if (it == container_.objectIndex_.end()) {
                continue;
            }

            // 削除登録
            // 描画中に削除されないように少し時間を置く
            // 本体コンテナは null で残る
            container_.waitDelete_.emplace_back(std::move(container_.objects_[it->second]), 10);
            // 空きインデックスに登録
            container_.freeIndex_.push(it->second);

            // 通常のインデックスコンテナからは削除
            container_.objectIndex_.erase(it);
        }

        container_.deleteHandle_.clear();
    }

    //---------------------------------------------------------------------------------
    /**
     * @brief    デストラクタ
     */
    Game_Object_Manager::~Game_Object_Manager() {
        clear();
    }

}