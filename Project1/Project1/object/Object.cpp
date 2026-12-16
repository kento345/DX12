#include "Object.h"

void Object::Initialize(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color) noexcept {
	world_ = DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
	color_ = color;
}

DirectX::XMMATRIX Object::world() const noexcept
{
	return world_;
}

DirectX::XMFLOAT4 Object::color() const noexcept
{
	return color_;
}
