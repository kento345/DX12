#pragma once
#include"Game_Object.h"

namespace game {
	class Quad : public Game_Object
	{
	public:
		Quad() = default;

		virtual ~Quad() = default;

	public:

		virtual void Initialize()noexcept override;

		virtual void Update() noexcept override;
	};
}
