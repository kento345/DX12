#pragma once

#include <d3d12.h>
#include <unordered_map>
#include <optional>
#include <vector>
#include <memory>


class Descriptor_Heap;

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
	DescriptorHeapContainer();

	~DescriptorHeapContainer();

	DescriptorHeapContainer(const DescriptorHeapContainer& r) = delete;
	DescriptorHeapContainer& operator=(const DescriptorHeapContainer& r) = delete;
	DescriptorHeapContainer(DescriptorHeapContainer&& r) = delete;
	DescriptorHeapContainer& operator=(DescriptorHeapContainer&& r) = delete;

private:
	std::unordered_map<UINT, std::unique_ptr<Descriptor_Heap>> map_{};
};

