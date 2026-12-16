#include "triangle.h"
#include<cmath>


void Triangle::Update() noexcept
{
	move_ += 0.01f; // 移動速度を加算
	world_ = DirectX::XMMatrixTranslation(0.0f, std::sinf(move_) * 1.5f, 0.0f); // 移動行列を設定
}