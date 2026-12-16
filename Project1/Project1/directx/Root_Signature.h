#pragma once

#include"Device.h"

class Root_Signature final
{
public:
	Root_Signature() = default;
	
	~Root_Signature() = default;

public:
	[[nodiscard]] bool create()noexcept;

	[[nodiscard]] ID3D12RootSignature* get()const noexcept;

private:
	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_{};
};

