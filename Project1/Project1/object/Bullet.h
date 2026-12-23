#pragma once
#include"Game_Object.h"

namespace game {

	class Bullet final : public Game_Object
	{
	public:

		Bullet() = default;
		using Game_Object::Game_Object;
		
		virtual ~Bullet() = default;
		
	public:

		virtual void Initialize()noexcept override;

		virtual void Update() noexcept override;

	public:

		virtual void OnHit() noexcept override;

		virtual UINT64 hittargetTypeId() noexcept override;
	};
}