#pragma once
#include"../directx/Device.h"
#include"../directx/Command_List.h"

#include<DirectXMath.h>	
#include<vector>
#include<cassert>

namespace {
	struct Vertex
	{
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT4 color;
	};

	struct PolygonData
	{
		std::vector<Vertex> vertices_ = {};
		std::vector<uint16_t> indices_ = {};
	};
}


class TemplatePolygon
{
public:

    TemplatePolygon() = default;
	
	virtual ~TemplatePolygon() = default;

public:
	[[nodiscard]] virtual bool create(const Device& device) noexcept {
		if (polygonData_.vertices_.empty() || polygonData_.indices_.empty()) {
			assert(false && "頂点データまたはインデックスデータが空です");
			return false;
		}
		if (!createVertexBuffer(device)) {
			return false;
		}
		if (!createIndexBuffer(device)) {
			return false;
		}
		return true;	
	}

	[[nodiscard]] virtual void draw(const Command_List& command_list) noexcept {
		command_list.get()->IASetVertexBuffers(0, 1, &vertexBufferView_);
		command_list.get()->IASetIndexBuffer(&indexBufferView_);
		command_list.get()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		command_list.get()->DrawIndexedInstanced(static_cast<UINT>(polygonData_.indices_.size()), 1, 0, 0, 0);
	}

	[[nodiscard]] virtual bool createVertexBuffer(const Device& device) noexcept {
		//頂点データサイズ
		const auto vertexBufferSize = polygonData_.vertices_.size() * sizeof(Vertex);

		D3D12_HEAP_PROPERTIES heapProperty{};
		heapProperty.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapProperty.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProperty.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN; 
		heapProperty.CreationNodeMask = 1; 
		heapProperty.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC resourceDesc{};
		resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		resourceDesc.Alignment = 0;
		resourceDesc.Width = vertexBufferSize;
		resourceDesc.Height = 1;
		resourceDesc.DepthOrArraySize = 1;
		resourceDesc.MipLevels = 1;
		resourceDesc.Format = DXGI_FORMAT_UNKNOWN;
		resourceDesc.SampleDesc.Count = 1;
		resourceDesc.SampleDesc.Quality = 0;
		resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		resourceDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		auto res = device.get()->CreateCommittedResource(
			&heapProperty,
			D3D12_HEAP_FLAG_NONE,
			&resourceDesc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&vertexBuffer_)
		);
		if (FAILED(res)) {
			assert(false && "頂点バッファの作成失敗");
			return false;
		}

		Vertex* data = {};
		res = vertexBuffer_->Map(0, nullptr, reinterpret_cast<void**>(&data));
		if (FAILED(res)) {
			assert(false && "頂点バッファのマップ失敗");
			return false;
		}

		memcpy_s(data, vertexBufferSize, polygonData_.vertices_.data(), vertexBufferSize);

		vertexBuffer_->Unmap(0, nullptr);

		vertexBufferView_.BufferLocation = vertexBuffer_->GetGPUVirtualAddress();
		vertexBufferView_.SizeInBytes = vertexBufferSize;
		vertexBufferView_.StrideInBytes = sizeof(Vertex);

		return true;
	}

	[[nodiscard]] virtual bool createIndexBuffer(const Device& device) noexcept {
		//インデックスデータサイズ
		const auto indexBufferSize = polygonData_.indices_.size() * sizeof(uint16_t);

		D3D12_HEAP_PROPERTIES heapProperty{};
		heapProperty.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapProperty.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProperty.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProperty.CreationNodeMask = 1;
		heapProperty.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC resourceDesc{};
		resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		resourceDesc.Alignment = 0;
		resourceDesc.Width = indexBufferSize;
		resourceDesc.Height = 1;
		resourceDesc.DepthOrArraySize = 1;
		resourceDesc.MipLevels = 1;
		resourceDesc.Format = DXGI_FORMAT_UNKNOWN;
		resourceDesc.SampleDesc.Count = 1;
		resourceDesc.SampleDesc.Quality = 0;
		resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		resourceDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		auto res = device.get()->CreateCommittedResource(
			&heapProperty,
			D3D12_HEAP_FLAG_NONE,
			&resourceDesc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&indexBuffer_)
		);
		if (FAILED(res)) {
			assert(false && "インデックスバッファの作成失敗");
			return false;
		}

		uint16_t* data = {};
		res = indexBuffer_->Map(0, nullptr, reinterpret_cast<void**>(&data));
		if (FAILED(res)) {
			assert(false && "インデックスバッファのマップ失敗");
			return false;
		}

		memcpy_s(data, indexBufferSize, polygonData_.indices_.data(), indexBufferSize);

		indexBuffer_->Unmap(0, nullptr);

		indexBufferView_.BufferLocation = indexBuffer_->GetGPUVirtualAddress();
		indexBufferView_.SizeInBytes = indexBufferSize;
		indexBufferView_.Format = DXGI_FORMAT_R16_UINT;

		return true;
	}

protected:
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexBuffer_;
	Microsoft::WRL::ComPtr<ID3D12Resource> indexBuffer_;

	D3D12_VERTEX_BUFFER_VIEW vertexBufferView_{};
	D3D12_INDEX_BUFFER_VIEW indexBufferView_{};

	PolygonData polygonData_;
};

