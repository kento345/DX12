#pragma once

#include"Device.h"
#include"../window/Window.h"
#include"../directx/Descriptor_Heap.h"

class DepthBuffer final
{
public:
	DepthBuffer() = default;
	
	~DepthBuffer() = default;

	[[nodiscard]] bool create(const std::unique_ptr<Window>& window)noexcept;

	[[nodiscard]] ID3D12Resource* depthBuffer()const noexcept;

	[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE getCpuDescriptorHandle()const noexcept;

private :
	Microsoft::WRL::ComPtr<ID3D12Resource> depthBuffer_{};
	D3D12_CPU_DESCRIPTOR_HANDLE handle_{};
};

