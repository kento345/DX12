#pragma once
#include"Object.h"



class Enemy : public Object
{
public:
	struct ConstantBufferData
	{
		DirectX::XMMATRIX world_{};
		DirectX::XMFLOAT4 color_{};
	};

	Enemy() = default;
    ~Enemy() = default;

    void Initialize() noexcept override;
	
	void Update() noexcept override;

private:
	// 敵の移動速度
	float move_ = {};
};
