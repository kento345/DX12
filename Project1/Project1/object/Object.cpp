#include "Object.h"

DirectX::XMMATRIX Object::world() const noexcept
{
	return world_;
}

DirectX::XMFLOAT4 Object::color() const noexcept
{
	return color_;
}
