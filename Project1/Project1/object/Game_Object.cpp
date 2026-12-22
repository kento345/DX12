#include "Game_Object.h"
#include"../draw_resource/ShapeContainer.h"
#include<cmath>

namespace {
	struct ConstBufferData {
		DirectX::XMMATRIX world_{};  /// ワールド行列
		DirectX::XMFLOAT4 color_{};  /// カラー(RGBA)
	};
}

namespace game {
	void Game_Object::Initialize() noexcept {
		createDrawBuffer();
	}

	void Game_Object::Update() noexcept
	{
	}

	void Game_Object::setDrawCommand(const Command_List& commandList, UINT slot)noexcept {
		Object::setDrawCommand(commandList, slot);
		ShapeContainer::Instance().draw(commandList,shapeId_);
	}

	void Game_Object::createDrawBuffer()noexcept {
		if (!constantBuffer_.create(sizeof(ConstBufferData))) {
			assert(false && "GameObjectコンスタントバッファの作成に失敗");
		}
	}

	void Game_Object::updateDrawBuffer() noexcept
	{
		Object::updateConstantBuffer(ConstBufferData{ DirectX::XMMatrixTranspose(world_),color_ });
	}

	void Game_Object::setHandle(UINT64 handle) noexcept
	{
		handle_ = handle;
	}

	UINT64 Game_Object::handle() const noexcept
	{
		return handle_;
	}

	void Game_Object::set(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT3 rot, DirectX::XMFLOAT3 scale, DirectX::XMFLOAT4 color, UINT64 shapeId) noexcept
	{
		DirectX::XMMATRIX matScale = DirectX::XMMatrixScaling(scale.x, scale.y, scale.z);
		DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(rot.x, rot.y, rot.z);
		DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
		world_ = matScale * rotation * translation;

		color_ = color;

		shapeId_ = shapeId;

		radius_ = (scale.x + scale.y + scale.z) / (3.0f * 2.0f);
	}

	DirectX::XMMATRIX Game_Object::world() const noexcept
	{
		return world_;
	}

	DirectX::XMFLOAT4 Game_Object::color() const noexcept
	{
		return color_;
	}




}