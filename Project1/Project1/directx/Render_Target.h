#pragma once

#include"Device.h"
#include"Descriptor_Heap.h"
#include"Swap_Chain.h"
#include<vector>

class Render_Target final
{
public:
	Render_Target() = default;
	
	~Render_Target();

public:
	[[nodiscard]] bool createBackBuffer(const Swap_Chain& swapChain)noexcept;

	[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE getCpuDescriptorHandle(UINT index)const noexcept;

	[[nodiscard]] ID3D12Resource* get(uint32_t index)const noexcept;

private:
	std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> renderTargets_{};
};

