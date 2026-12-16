#pragma once

#include<DirectXMath.h>

class Object
{
public:

	struct ConstBufferData {
		DirectX::XMMATRIX world_{};  /// ワールド行列
		DirectX::XMFLOAT4 color_{};  /// カラー(RGBA)
	};

	Object() = default;

    virtual ~Object() = default;

	virtual void Initialize(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color) noexcept;

	// オブジェクトの更新処理
     virtual void Update() noexcept = 0;

	 [[nodiscard]] virtual DirectX::XMMATRIX world() const noexcept;
	
	 [[nodiscard]] virtual DirectX::XMFLOAT4 color() const noexcept;

protected:
	DirectX::XMMATRIX world_ = DirectX::XMMatrixIdentity();
	DirectX::XMFLOAT4 color_ = { 1.0f, 1.0f, 1.0f, 1.0f };
};

