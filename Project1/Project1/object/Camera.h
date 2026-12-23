#pragma once
#include"../window/Window.h"
#include"Object.h"
#include<DirectXMath.h>

namespace game {
	class Camera final : public Object
	{
	public:

		Camera() = default;

		virtual ~Camera() = default;

	public:
		// カメラの初期化
		void Initialize(const std::unique_ptr<Window>& window) noexcept;

		// カメラの更新
		void Update() noexcept;

	public:

		virtual void createDrawBuffer()noexcept override;

		virtual void updateDrawBuffer()noexcept override;

	public:

		// ビュー行列の取得
		[[nodiscard]] DirectX::XMMATRIX XM_CALLCONV view() const noexcept;

		// 射影行列の取得
		[[nodiscard]] DirectX::XMMATRIX XM_CALLCONV projection() const noexcept;

	private:
		DirectX::XMMATRIX view_{}; // ビュー行列
		DirectX::XMMATRIX projection_{}; // 射影行列

		DirectX::XMFLOAT3 position_{}; // カメラの位置
		DirectX::XMFLOAT3 target_{}; // カメラの注視点
		DirectX::XMFLOAT3 up_{}; // カメラの上方向}
	};

}
