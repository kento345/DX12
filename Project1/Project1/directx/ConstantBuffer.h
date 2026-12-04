#pragma once

#include"Device.h"
#include"Descriptor_Heap.h"

class ConstantBuffer final
{
public:
	ConstantBuffer() = default;
	
	~ConstantBuffer() = default;

	[[nodiscard]] bool create(Device& device, Descriptor_Heap& descriptorHeap, UINT bufferSize,UINT descriptorIndex) noexcept;

	[[nodiscard]] ID3D12Resource* constantBuffer() const noexcept;
	
	[[nodiscard]] D3D12_GPU_DESCRIPTOR_HANDLE getGPUDescriptorHandle() const noexcept;

private:
	Microsoft::WRL::ComPtr<ID3D12Resource> constantBuffer_{}; // 定数バッファリソース
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_{}; // GPUディスクリプタハンドル 
};

