#pragma once
#include"Device.h"

#include<optional>
#include<unordered_map>
#include<memory>

class DescriptorHeap;

class DescriptorHeapContainer final
{
public:

	static DescriptorHeapContainer& Instance() noexcept {
		static DescriptorHeapContainer instance;
		return instance;
	}
	
public:
	[[nodiscard]] bool create(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT numDescriptors, bool shaderVisible = false)noexcept;

	void applyPendingFree()noexcept;

	[[nodiscard]] ID3D12DescriptorHeap* get(D3D12_DESCRIPTOR_HEAP_TYPE type)const noexcept;

	[[nodiscard]] std::optional<UINT> allocaterDescriptor(D3D12_DESCRIPTOR_HEAP_TYPE type)noexcept;

	void releaseDescriptor(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT descriptorIndex)noexcept;


private:
	DescriptorHeapContainer() = default;

	~DescriptorHeapContainer() = default;

	DescriptorHeapContainer(const DescriptorHeapContainer& r) = delete;
	DescriptorHeapContainer& operator=(const DescriptorHeapContainer& r) = delete;
	DescriptorHeapContainer(DescriptorHeapContainer&& r) = delete;
	DescriptorHeapContainer& operator=(DescriptorHeapContainer&& r) = delete;

private:
	std::unordered_map<UINT, std::unique_ptr<DescriptorHeap>> map_{};
};

