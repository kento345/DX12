#include "Camera.h"
#include<cmath>

#include"../window/Input.h"

namespace {
	constexpr float eyeMoveSpeed = 0.1f; // カメラの移動速度
	constexpr float destTargetToView = -5.0f; // 注視点からビュー行列までの距離
}

struct ConstantBufferData
{
	DirectX::XMMATRIX view_{};
	DirectX::XMMATRIX projection_{};
};


namespace game {
	void Camera::Initialize(const std::unique_ptr<Window>& window) noexcept
	{
		createDrawBuffer();

		position_ = DirectX::XMFLOAT3{ 0.0f, 1.5f, destTargetToView }; // カメラの初期位置
		target_ = DirectX::XMFLOAT3{ 0.0f, 0.0f, 10.0f }; // 注視点の初期位置
		up_ = DirectX::XMFLOAT3{ 0.0f, 1.0f, 0.0f }; // 上方向の初期値

		projection_ = DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, window->Size().first / window->Size().second, 0.1f, 100.0f); // 射影行列の初期化
	}

	void Camera::Update() noexcept
	{
/*		static float angle = 0.0f;

		if (Input::Instance().getKey('A')) {
			angle += eyeMoveSpeed; // カメラの回転角度を更新
			position_.x = destTargetToView * std::sinf(angle); // カメラの位置を更新
			position_.z = destTargetToView * std::cosf(angle); // カメラの位置を更新
		}
		if (Input::Instance().getKey('D')) {
			angle -= eyeMoveSpeed; // カメラの回転角度を更新
			position_.x = destTargetToView * std::sinf(angle); // カメラの位置を更新
			position_.z = destTargetToView * std::cosf(angle); // カメラの位置を更新
		}*/

		view_ = DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&position_), DirectX::XMLoadFloat3(&target_), DirectX::XMLoadFloat3(&up_)); // ビュー行列の更新
	}

	void Camera::createDrawBuffer() noexcept {
		if (!constantBuffer_.create(sizeof(ConstantBufferData))) {
			assert(false && "カメラ用コンスタントバッファの作成に失敗しました");
		}
	}

	void Camera::updateDrawBuffer() noexcept {
		Object::updateConstantBuffer(ConstantBufferData{ DirectX::XMMatrixTranspose(view_), DirectX::XMMatrixTranspose(projection_) });
	}

	DirectX::XMMATRIX XM_CALLCONV Camera::view() const noexcept
	{
		return view_;
	}

	DirectX::XMMATRIX XM_CALLCONV Camera::projection() const noexcept
	{
		return projection_;
	}
}