#include "Shader.h"
#include<cassert>
#include<string>

#include<d3dcompiler.h>
#pragma comment(lib,"d3dcompiler.lib")

bool Shader::create(const Device& device) noexcept
{
    const std::string filePath = "asset/shader.hlsl";
    const std::wstring temp = std::wstring(filePath.begin(), filePath.end());
    Microsoft::WRL::ComPtr<ID3DBlob> error{};

    auto res = D3DCompileFromFile(temp.data(), nullptr, nullptr, "vs", "vs_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &vertexShader_, &error);
    if (FAILED(res)) {
        char* p = static_cast<char*>(error->GetBufferPointer());
        assert(false && "頂点シェーダのコンパイルに失敗");
    }
    res = D3DCompileFromFile(temp.data(), nullptr, nullptr, "ps", "ps_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &pixelShader_,&error);
    if (FAILED(res)) {
        char* p = static_cast<char*>(error->GetBufferPointer());
        assert(false && "ピクセルシェーダのコンパイルに失敗");
    }

    return true;
}

ID3DBlob* Shader::vertexShader() const noexcept
{
    if (!vertexShader_) {
        assert(false && "頂点シェーダが未作成");
    }
    return vertexShader_.Get();
}

ID3DBlob* Shader::pixelShader() const noexcept
{
    if (!pixelShader_) {
        assert(false && "ピクセルシェーダが未作成");
    }
    return pixelShader_.Get();
}
