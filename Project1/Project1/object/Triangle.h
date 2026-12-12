#pragma once
#include"Object.h"



class Triangle : public Object
{
public:
	Triangle() = default;
    ~Triangle() = default;

    void Initialize() noexcept override;
	
	void Update() noexcept override;

private:
	// 敵の移動速度
	float move_ = {};
};
