#pragma once

#include"Device.h"
#include"Descriptor_Heap.h"
#include"../window/Window.h"

class DepthBuffer final
{
public:
	DepthBuffer() = default;
	
	~DepthBuffer() = default;

	[[nodiscard]] bool create(const Descriptor_Heap& heap,const Window& window)noexcept;

	[[nodiscard]] ID3D12Resource* depthBuffer()const noexcept;

	[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE getCpuDescriptorHandle()const noexcept;

private :
	Microsoft::WRL::ComPtr<ID3D12Resource> depthBuffer_{};
	D3D12_CPU_DESCRIPTOR_HANDLE handle_{};
};

