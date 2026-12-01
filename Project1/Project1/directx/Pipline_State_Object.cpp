#include "Pipline_State_Object.h"

#include<cassert>

bool Pipline_State_Object::create(const Device& device, const Shader& shader, const Root_Signature& rootSignature) noexcept
{
	D3D12_INPUT_ELEMENT_DESC inputElementDesces[] = {
		{"POSITION",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,0,D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,0},
		{"COLOR",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,12,D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,0}
	};

	D3D12_RASTERIZER_DESC rasterizeDesc{};
	rasterizeDesc.FillMode = D3D12_FILL_MODE_SOLID;
	rasterizeDesc.CullMode = D3D12_CULL_MODE_BACK;
	rasterizeDesc.ForcedSampleCount = false;
	rasterizeDesc.DepthBias = D3D12_DEFAULT_DEPTH_BIAS;
	rasterizeDesc.DepthBiasClamp = D3D12_DEFAULT_DEPTH_BIAS_CLAMP;
	rasterizeDesc.SlopeScaledDepthBias = D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS;
	rasterizeDesc.DepthClipEnable = true;
	rasterizeDesc.MultisampleEnable = false;
	rasterizeDesc.AntialiasedLineEnable = false;
	rasterizeDesc.ForcedSampleCount = 0;
	rasterizeDesc.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

	const D3D12_RENDER_TARGET_BLEND_DESC defaultRenderTargetBlendDesc = {
		FALSE,
		FALSE,
		D3D12_BLEND_ONE,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_BLEND_ONE,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_LOGIC_OP_NOOP,
		D3D12_COLOR_WRITE_ENABLE_ALL,
	};
	D3D12_BLEND_DESC blendDesc{};
	blendDesc.AlphaToCoverageEnable = false;
	blendDesc.IndependentBlendEnable = false;
	for (UINT i = 0;i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT;i++) {
		blendDesc.RenderTarget[i] = defaultRenderTargetBlendDesc;
	}

	D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc{};
	psoDesc.InputLayout = { inputElementDesces,_countof(inputElementDesces) };
	psoDesc.pRootSignature = rootSignature.get();
	psoDesc.VS = { shader.vertexShader()->GetBufferPointer(),shader.vertexShader()->GetBufferSize() };
	psoDesc.PS = { shader.pixelShader()->GetBufferPointer(),shader.pixelShader()->GetBufferSize() };
	psoDesc.RasterizerState = rasterizeDesc;
	psoDesc.BlendState = blendDesc;
	psoDesc.DepthStencilState.DepthEnable = false;
	psoDesc.DepthStencilState.StencilEnable = false;
	psoDesc.SampleMask = UINT_MAX;
	psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	psoDesc.NumRenderTargets = 1;
	psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
	psoDesc.SampleDesc.Count = 1;
	auto res = device.get()->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&piplinState_));
	if (FAILED(res)) {
		assert(false && "パイプラインステートの作成に失敗");
	}

	return true;
}

ID3D12PipelineState* Pipline_State_Object::get() const noexcept
{
	if (!piplinState_) {
		assert(false && "パイプラインステートが未作成");
	}
	return piplinState_.Get();
}
