#include "triangle.h"
#include"../draw_resource/ShapeContainer.h"
#include"../draw_resource/Triangle_Polygon.h"


namespace game {
	void Triangle::Initialize()noexcept {
		Game_Object::Initialize();

		auto triId = ShapeContainer::Instance().create<Triangle_Polygon>();
		set({ 0.0f, 0.0f, 30.0f }, { 0.0f, 0.0f, 0.0f }, { 10.0f, 10.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1 }, triId);
	}

	void Triangle::Update() noexcept
	{
		
	}

	void Triangle::OnHit()noexcept {
		color_.y *= 0.95f;
		color_.z += 0.95f;
	}

}