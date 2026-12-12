#include "triangle.h"
#include<cmath>

void Triangle::Initialize() noexcept
{
	world_ = DirectX::XMMatrixTranslation(0.0, 0.0, 0.0);
	color_ = DirectX::XMFLOAT4{ 0.1f, 1.0f, 1.0f, 1.0f }; // 赤色に設定
}

void Triangle::Update() noexcept
{
	move_ += 0.01f; // 移動速度を加算
	world_ = DirectX::XMMatrixTranslation(0.0f, std::sinf(move_) * 1.5f, 0.0f); // 移動行列を設定
}