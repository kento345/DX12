#pragma once

#include"Device.h"
#include"Shader.h"
#include"Root_Signature.h"

class Pipline_State_Object final
{
public:
	Pipline_State_Object() = default;
	
	~Pipline_State_Object() = default;

public:

	[[nodiscard]] bool create(const Device& device, const Shader& shader, const Root_Signature& rootSignature)noexcept;

	[[nodiscard]] ID3D12PipelineState* get()const noexcept;
private:
	Microsoft::WRL::ComPtr<ID3D12PipelineState> piplinState_{};
};

