#pragma once

#include"Device.h"
#include"Descriptor_Heap.h"

class ConstantBuffer final
{
public:
	ConstantBuffer() = default;
	
	~ConstantBuffer();

	[[nodiscard]] bool create(UINT bufferSize) noexcept;

	[[nodiscard]] ID3D12Resource* constantBuffer() const noexcept;
	
	[[nodiscard]] D3D12_GPU_DESCRIPTOR_HANDLE getGPUDescriptorHandle() const noexcept;

private:
	Microsoft::WRL::ComPtr<ID3D12Resource> constantBuffer_{}; // 定数バッファリソース
	UINT descriptorIndex_{};
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_{}; // GPUディスクリプタハンドル 
};

