#pragma once

#include"Game_Object.h"
#include<functional>
#include <memory>


namespace game {
	class Game_Object_Manager final
	{
	public:
		static Game_Object_Manager& Instance() {
			static Game_Object_Manager instance;
			return instance;
		}


	public:	

		void Update() noexcept;

		void postUpdate() noexcept;
	   
		void draw(const Command_List& commandList)noexcept;

		void clear()noexcept;

		[[nodiscard]] std::optional<Game_Object*> gameObject(UINT64 handle)noexcept;

		void registerHit(UINT64 handle)noexcept;

		void registerDelete(UINT64 handle)noexcept;

	public:

		template <typename T, typename... Args>
		[[nodiscard]] UINT64 createObject(Args&&... args) noexcept {
			static_assert(std::is_base_of<Game_Object, T>::value, "GameObject ではない物を作ろうとしています");
			const auto handle = ++counter_;

			
			auto func = [... a = std::forward<Args>(args)]() mutable {

				auto p = std::make_unique<T>(std::move(a)...);
				p->setTypeId(id::get<T>());
				return p;
			};

			registerCreation(std::move(func), handle);

			return handle;
		}

	private:
		void registerCreation(std::function<std::unique_ptr<Game_Object>()> creation, const UINT64 handle) noexcept;

		void registerWaitDelete() noexcept;

	private:
		//コンストラクタ
		Game_Object_Manager() = default;

		//デストラクタ
		~Game_Object_Manager();

		//-コピーとムーブの禁止
		Game_Object_Manager(const Game_Object_Manager& r) = delete;
		Game_Object_Manager& operator=(const Game_Object_Manager& r) = delete;
		Game_Object_Manager(Game_Object_Manager&& r) = delete;
		Game_Object_Manager& operator=(Game_Object_Manager&& r) = delete;


	private:
		UINT64 counter_{};
	};
}