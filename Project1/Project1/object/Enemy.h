#pragma once
#include"Game_Object.h"


namespace game {
	class Enemy : public Game_Object
	{
	public:
		Enemy() = default;
		virtual ~Enemy() = default;

	public:

		virtual void Initialize() noexcept override;


		virtual void Update() noexcept override;


		virtual void OnHit() noexcept override;

	};
}