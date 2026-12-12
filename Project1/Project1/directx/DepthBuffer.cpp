#include "DepthBuffer.h"
#include<cassert>

bool DepthBuffer::create(const Descriptor_Heap& heap, const Window& window) noexcept
{
	return false;
}

ID3D12Resource* DepthBuffer::depthBuffer() const noexcept
{
	assert(depthBuffer_ && "デプスバッファが未作成");
	return depthBuffer_.Get();
}

D3D12_CPU_DESCRIPTOR_HANDLE DepthBuffer::getCpuDescriptorHandle() const noexcept
{
	assert(depthBuffer_ && "デプスバッファが未作成");
	return handle_;
}
