#pragma once
#include"Device.h"

class Shader final
{
public:
	Shader() = default;
	
	~Shader() = default;
public:

	[[nodiscard]] bool create(const Device& device)noexcept;

	[[nodiscard]] ID3DBlob* vertexShader()const noexcept;

	[[nodiscard]] ID3DBlob* pixelShader()const noexcept;

private:
	Microsoft::WRL::ComPtr<ID3DBlob> vertexShader_{};
	Microsoft::WRL::ComPtr<ID3DBlob> pixelShader_{};
};

