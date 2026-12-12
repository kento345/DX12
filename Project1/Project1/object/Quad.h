#pragma once
#include"Object.h"

class Quad : public Object
{
public:
	Quad() = default;
	
	~Quad() = default;

public:
	void Initialize()noexcept override;

	void Update() noexcept override;
};

