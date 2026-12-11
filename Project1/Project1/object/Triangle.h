#pragma once
#include"Object.h"



class Triangle : public Object
{
public:
    struct ConstBufferData {
        DirectX::XMMATRIX world_{};  /// ワールド行列
        DirectX::XMFLOAT4 color_{};  /// カラー(RGBA)
    };

	Triangle() = default;
    ~Triangle() = default;

    void Initialize() noexcept override;
	
	void Update() noexcept override;

    virtual DirectX::XMMATRIX world()const noexcept override;
    
    virtual DirectX::XMFLOAT4 color()const noexcept override;
private:
	// 敵の移動速度
	float move_ = {};
};
