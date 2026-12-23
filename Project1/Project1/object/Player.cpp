#include "Player.h"
#include"../window/Input.h"
#include"../draw_resource/ShapeContainer.h"
#include"../draw_resource/Quad_Polygon.h"
#include"Bullet.h"

#include"Game_Object_Manager.h"


namespace game {
	void Player::Initialize() noexcept
	{
		Game_Object::Initialize();

		auto quadId = ShapeContainer::Instance().create<Quad_Polygon>();
		set({ -.2f, 0.0f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { .0f, 1, .0f, 1 }, quadId);
	}

	void Player::Update() noexcept
	{
        Game_Object::Update();

        constexpr float moveSpeed = 0.05f;
        // 入力処理
        DirectX::XMFLOAT3 pos{};
        if (Input::Instance().getKey('W')) {
            pos.z += moveSpeed;
        }
        if (Input::Instance().getKey('S')) {
            pos.z -= moveSpeed;
        }
        if (Input::Instance().getKey('A')) {
            pos.x -= moveSpeed;
        }
        if (Input::Instance().getKey('D')) {
            pos.x += moveSpeed;
        }
        DirectX::XMVECTOR temp = DirectX::XMVectorSet(pos.x, pos.y, pos.z, 0.0f);
        world_.r[3] = DirectX::XMVectorAdd(world_.r[3], temp);
        

        if (Input::Instance().getTrigger('B')) {
            game::Game_Object_Manager::Instance().createObject<Bullet>(handle());
        }

	}
}