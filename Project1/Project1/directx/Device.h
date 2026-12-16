#pragma once
#include<d3d12.h>
#include"DXGI.h"
#include<wrl/client.h>


class Device final
{
public:

	static Device& Instance() noexcept{
		static Device instance;
		return instance;
	}

public:
	[[nodiscard]] bool create(const DXGI& dxgi)noexcept;

	[[nodiscard]] ID3D12Device* get()const noexcept;
private:
	Microsoft::WRL::ComPtr<ID3D12Device> device_{};
};

