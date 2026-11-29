#include "Shader.h"
#include<cassert>

bool Shader::create(const Device& device) noexcept
{
    return false;
}

ID3DBlob* Shader::vertexShader() const noexcept
{
    if (!vertexShader_) {
        //assert(false && "頂点シェーダ")
    }
    return vertexShader_.Get();
}

ID3DBlob* Shader::pixelShader() const noexcept
{
    if (!pixelShader_) {
        assert(false && "");
    }
    return pixelShader_.Get();
}
