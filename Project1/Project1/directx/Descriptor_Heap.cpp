#include "Descriptor_Heap.h"
#include "Device.h"
#include <cassert>
#include<wrl/client.h>


class Descriptor_Heap {
public:
    Descriptor_Heap() = default;
    
    ~Descriptor_Heap() = default;

public:

    [[nodiscard]] bool create(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT numDescriptors, bool shaderVisible) noexcept
    {
        D3D12_DESCRIPTOR_HEAP_DESC heapDesc{};
        heapDesc.Type = type;
        heapDesc.NumDescriptors = numDescriptors;
        heapDesc.Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

        type_ = type;

        auto hr = Device::Instance().get()->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&descriptorHeap_));
        if (FAILED(hr)) {
            assert(false && "ディスクリプタヒープの作成に失敗 ");
            return false;
        }

        maxDescriptorCount_ = numDescriptors;
        for (UINT i = 0;i < maxDescriptorCount_;i++) {
            freeIndeces_.push_back(i);
        }

        return true;
    }

    void applyPendingFree()noexcept {
        if (pendingFreeIndeices_.empty()) {
            return;
        }
        for (auto i : pendingFreeIndeices_) {
            freeIndeces_.push_back(i);
        }
        pendingFreeIndeices_.clear();
    }

    [[nodiscard]] ID3D12DescriptorHeap* get() const noexcept
    {
        if (!descriptorHeap_) {
            assert(false && "ディスクリプタヒープが未作成");
        }
        return descriptorHeap_.Get();
    }

    [[nodiscard]] D3D12_DESCRIPTOR_HEAP_TYPE getType() const noexcept
    {
        if (!descriptorHeap_) {
            assert(false && "ディスクリプタヒープのタイプが未設定 ");
        }
        return type_;
    }

    [[nodiscard]] std::optional<UINT> allocateDescriptor()noexcept {
        if (freeIndeces_.empty()) {
            assert(false && "ディスクリプタの空きがありません");
            return std::nullopt;
        }
        const auto index = freeIndeces_.back();
        freeIndeces_.pop_back();
        return index;
    }

    void releaseDescriptor(UINT descriptorIndex)noexcept {
        pendingFreeIndeices_.push_back(descriptorIndex);
    }


private:
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> descriptorHeap_{};
    D3D12_DESCRIPTOR_HEAP_TYPE type_{};
    UINT maxDescriptorCount_{};
    std::vector<UINT> freeIndeces_{};
    std::vector<UINT> pendingFreeIndeices_{};
};

DescriptorHeapContainer::DescriptorHeapContainer() = default;

DescriptorHeapContainer::~DescriptorHeapContainer() {
    map_.clear();
}

bool DescriptorHeapContainer::create(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT numDescriptors, bool shaderVisible) noexcept
{
    if (map_.find(type) != map_.end()) {
        return false;
    }

    auto p = std::make_unique<Descriptor_Heap>();
    if (p->create(type, numDescriptors, shaderVisible)) {
        map_.emplace(type, std::move(p));
    }

    return true;
}

void DescriptorHeapContainer::applyPendingFree() noexcept
{
    for (auto& [key, p] : map_) {
        p->applyPendingFree();
    }
}

ID3D12DescriptorHeap* DescriptorHeapContainer::get(D3D12_DESCRIPTOR_HEAP_TYPE type) const noexcept
{
    const auto it = map_.find(type);
    if (it == map_.end()) {
        assert(false && "ディスクリプタヒープがありません");
        return nullptr;
    }

    return it->second->get();
}

std::optional<UINT> DescriptorHeapContainer::allocaterDescriptor(D3D12_DESCRIPTOR_HEAP_TYPE type) noexcept
{
    const auto it = map_.find(type);
    if (it == map_.end()) {
        assert(false && "ディスクリプタヒープがありません");
        return std::nullopt;
    }

    return it->second->allocateDescriptor();
}

void DescriptorHeapContainer::releaseDescriptor(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT descriptorIndex) noexcept
{
    const auto it = map_.find(type);
    if (it == map_.end()) {
        assert(false && "ディスクリプタヒープがありません");
    }

    return it->second->releaseDescriptor(descriptorIndex);
}
