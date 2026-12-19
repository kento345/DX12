#include "ConstantBuffer.h"
#include<cassert>

namespace {
	constexpr auto heapType_ = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
}

ConstantBuffer::~ConstantBuffer() {
	DescriptorHeapContainer::Instance().releaseDescriptor(heapType_, descriptorIndex_);
}

bool ConstantBuffer::create(UINT bufferSize) noexcept
{
	const auto size = (sizeof(bufferSize) + 255) & ~255; // 256バイト境界に揃える

	D3D12_HEAP_PROPERTIES heapProps{};
	heapProps.Type = D3D12_HEAP_TYPE_UPLOAD; // アップロード用ヒープ 
	D3D12_RESOURCE_DESC resourceDesc{};
	resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER; // バッファリソース
	resourceDesc.Width = size;
	resourceDesc.Height = 1;
	resourceDesc.DepthOrArraySize = 1;
	resourceDesc.MipLevels = 1;
	resourceDesc.Format = DXGI_FORMAT_UNKNOWN;
	resourceDesc.SampleDesc.Count = 1;
	resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

	const auto res = Device::Instance().get()->CreateCommittedResource(
		&heapProps,
		D3D12_HEAP_FLAG_NONE,
		&resourceDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ, // 読み取り可能状態
		nullptr,
		IID_PPV_ARGS(&constantBuffer_)
	);
	if (FAILED(res)) {
		assert(false && "コンスタントバッファの作成に失敗");
		return false;
	}

	const auto descriptorIndex = DescriptorHeapContainer::Instance().allocaterDescriptor(heapType_);
	if (!descriptorIndex.has_value()) {
		assert(false && "コンスタントバッファのディスクリプタ確保に失敗");
		return false;
	}

	descriptorIndex_ = descriptorIndex.value();

	auto heap = DescriptorHeapContainer::Instance().get(heapType_);

	D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc{};
	cbvDesc.BufferLocation = constantBuffer_->GetGPUVirtualAddress();
	cbvDesc.SizeInBytes = size;

	UINT cbvDescriptorSize = Device::Instance().get()->GetDescriptorHandleIncrementSize(descriptorHeap.getType());

	// ディスクリプタヒープの開始ハンドルを取得
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = descriptorHeap.get()->GetCPUDescriptorHandleForHeapStart();
	// 指定されたインデックス分ハンドルを進める
	cpuHandle.ptr += descriptorIndex_ * cbvDescriptorSize;

	// コンスタントバッファビューとハンドルを関連付ける
	Device::Instance().get()->CreateConstantBufferView(&cbvDesc, cpuHandle);

	// GPU 用ディスクリプタハンドルを保存
	gpuHandle_ = descriptorHeap.get()->GetGPUDescriptorHandleForHeapStart();
	// 指定されたインデックス分ハンドルを進める
	gpuHandle_.ptr += descriptorIndex_ * cbvDescriptorSize;

	return true;
}

ID3D12Resource* ConstantBuffer::constantBuffer() const noexcept
{
	assert(constantBuffer_ && "コンスタントバッファが未作成");
	return constantBuffer_.Get();
}

D3D12_GPU_DESCRIPTOR_HANDLE ConstantBuffer::getGPUDescriptorHandle() const noexcept
{
	assert(constantBuffer_ && "コンスタントバッファが未作成");
	return gpuHandle_;
}
