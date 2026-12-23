#include "Bullet.h"
#include"Enemy.h"

#include"../draw_resource/ShapeContainer.h"
#include"../draw_resource/Quad_Polygon.h"

#include"../object/Game_Object_Manager.h"

namespace game {

	void Bullet::Initialize() noexcept
	{
		Game_Object::Initialize();

		auto quadId = ShapeContainer::Instance().create<Quad_Polygon>();

		DirectX::XMFLOAT3 parentPos{};
		if (auto parent = Game_Object_Manager::Instance().gameObject(parent_)) {
			DirectX::XMStoreFloat3(&parentPos, parent.value()->world().r[3]);
		}
		set(parentPos, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 0.3f }, quadId);
	}

	void Bullet::Update() noexcept
	{
		Game_Object::Update();

		constexpr float moveSpeed = 0.3f;

		DirectX::XMFLOAT3 pos{};
		pos.z += moveSpeed;

		world_ = DirectX::XMMatrixMultiply(world_, DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z));

		Game_Object_Manager::Instance().registerHit(handle());
	}

	void Bullet::OnHit() noexcept
	{
		Game_Object_Manager::Instance().registerDelete(handle());
	}

	UINT64 Bullet::hittargetTypeId() noexcept
	{
		return id::get<Enemy>();
	}

}