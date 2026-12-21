#pragma once
#include"Game_Object.h"


namespace game {
	class Triangle : public Game_Object
	{
	public:
		Triangle() = default;
		virtual ~Triangle() = default;

	public:

		virtual void Initialize() noexcept override;


		virtual void Update() noexcept override;


		virtual void OnHit() noexcept override;

	};
}