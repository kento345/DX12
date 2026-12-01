#include "Root_Signature.h"
#include<cassert>

bool Root_Signature::create(const Device& device) noexcept
{
	D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};
	rootSignatureDesc.NumParameters = 0;
	rootSignatureDesc.pParameters = nullptr;
	rootSignatureDesc.NumStaticSamplers = 0;
	rootSignatureDesc.pStaticSamplers = 0;
	rootSignatureDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    Microsoft::WRL::ComPtr<ID3DBlob> signature{};
	auto res = D3D12SerializeRootSignature(
		&rootSignatureDesc,
		D3D_ROOT_SIGNATURE_VERSION_1,
		&signature,
		nullptr);

	bool success = SUCCEEDED(res);
	if (!success) {
		assert(false && "ルートシグネチャのシリアライズに失敗");
	}
	else
	{
		res = device.get()->CreateRootSignature(0, signature->GetBufferPointer(), signature->GetBufferSize(), IID_PPV_ARGS(&rootSignature_));
		if (FAILED(res)) {
			assert(false && "ルートシグネチャの作成に失敗");
		}
	}


	return true;
}

ID3D12RootSignature* Root_Signature::get() const noexcept
{
	if (!rootSignature_) {
		assert(false && "ルートシグネチャの作成に失敗");
	}
	return rootSignature_.Get();
}
