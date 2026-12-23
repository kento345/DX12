#pragma once
#include"Game_Object.h"

namespace game {
	class Player : public Game_Object
	{
	public:
		Player() = default;

		virtual ~Player() = default;

	public:

		virtual void Initialize()noexcept override;

		virtual void Update() noexcept override;
	};
}
