#include "Pipline_State_Object.h"

#include<cassert>

bool Pipline_State_Object::create(const Shader& shader, const Root_Signature& rootSignature) noexcept
{
	D3D12_INPUT_ELEMENT_DESC inputElementDesces[] = {
		{"POSITION",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,0,D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,0},
		{"COLOR",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,12,D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,0}
	};

	// デプスステートの設定
	D3D12_DEPTH_STENCIL_DESC depthStateDesc{};
	depthStateDesc.DepthEnable = true;
	depthStateDesc.StencilEnable = false;
	depthStateDesc.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
	depthStateDesc.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
	// ブレンドステート
	// 描画結果の合成方法を設定する
	D3D12_RENDER_TARGET_BLEND_DESC renderTargetBlendDesc{};
	renderTargetBlendDesc.BlendEnable = true;
	// RGB 合成
	renderTargetBlendDesc.SrcBlend = D3D12_BLEND_SRC_ALPHA;
	renderTargetBlendDesc.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
	renderTargetBlendDesc.BlendOp = D3D12_BLEND_OP_ADD;
	// アルファ合成
	renderTargetBlendDesc.SrcBlendAlpha = D3D12_BLEND_ONE;
	renderTargetBlendDesc.DestBlendAlpha = D3D12_BLEND_ZERO;
	renderTargetBlendDesc.BlendOpAlpha = D3D12_BLEND_OP_ADD;
	// 書き込み対象のチャンネルを指定
	renderTargetBlendDesc.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
	// 設定可能な全てのレンダーターゲットに同じ設定を適用する
	D3D12_BLEND_DESC blendDesc{};
	for (UINT i = 0; i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT; ++i) {
		blendDesc.RenderTarget[i] = renderTargetBlendDesc;
	}

	D3D12_RASTERIZER_DESC rasterizeDesc{};
	//FillMode : 塗りつぶしか,輪郭か
	rasterizeDesc.FillMode = D3D12_FILL_MODE_SOLID;
	//rasterizeDesc.FillMode = D3D12_FILL_MODE_WIREFRAME;
	rasterizeDesc.CullMode = D3D12_CULL_MODE_NONE;
	rasterizeDesc.ForcedSampleCount = false;
	rasterizeDesc.DepthBias = D3D12_DEFAULT_DEPTH_BIAS;
	rasterizeDesc.DepthBiasClamp = D3D12_DEFAULT_DEPTH_BIAS_CLAMP;
	rasterizeDesc.SlopeScaledDepthBias = D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS;
	rasterizeDesc.DepthClipEnable = true;
	rasterizeDesc.MultisampleEnable = false;
	rasterizeDesc.AntialiasedLineEnable = false;
	rasterizeDesc.ForcedSampleCount = 0;
	rasterizeDesc.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

	D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc{};
	psoDesc.InputLayout = { inputElementDesces,_countof(inputElementDesces) };
	psoDesc.pRootSignature = rootSignature.get();
	psoDesc.VS = { shader.vertexShader()->GetBufferPointer(),shader.vertexShader()->GetBufferSize() };
	psoDesc.PS = { shader.pixelShader()->GetBufferPointer(),shader.pixelShader()->GetBufferSize() };
	psoDesc.RasterizerState = rasterizeDesc;
	psoDesc.BlendState = blendDesc;
	psoDesc.DepthStencilState = depthStateDesc;
	psoDesc.DSVFormat = DXGI_FORMAT_D32_FLOAT;
	psoDesc.SampleMask = UINT_MAX;
	psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	psoDesc.NumRenderTargets = 1;
	psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
	psoDesc.SampleDesc.Count = 1;
	auto res = Device::Instance().get()->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&piplinState_));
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
