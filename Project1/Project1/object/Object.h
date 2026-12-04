#pragma once

#include<DirectXMath.h>

class Object
{
public:
	Object() = default;

    virtual ~Object() = default;

	virtual void Initialize() noexcept = 0;

	// オブジェクトの更新処理
     virtual void Update() noexcept = 0;

	 [[nodiscard]] virtual DirectX::XMMATRIX world() const noexcept;
	
	 [[nodiscard]] virtual DirectX::XMFLOAT4 color() const noexcept;

protected:
	DirectX::XMMATRIX world_ = DirectX::XMMatrixIdentity();
	DirectX::XMFLOAT4 color_ = { 1.0f, 1.0f, 1.0f, 1.0f };
};

