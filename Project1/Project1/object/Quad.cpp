#include "Quad.h"

void Quad::Initialize() noexcept
{
	world_ = DirectX::XMMatrixTranslation(.0f, .0f, 1.0f);
	color_ = DirectX::XMFLOAT4(.0f, 1.0f, .0f, 1.0f);
}

void Quad::Update() noexcept
{

}
