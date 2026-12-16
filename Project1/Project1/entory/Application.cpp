#include "Application.h"

#include"../window/ScaleWindow.h"
#include"../window/FullScreen.h"
#include"../window/Input.h"

#include<cassert>
namespace {
	bool windowScale = false;
}

bool Application::initialize(HINSTANCE instance) noexcept
{
/*	if (windowScale) {
		auto win = std::make_unique<ScaleWindow>();
		if (S_OK != win->create(instance, APP_NAME, 1280, 720)) {
			assert(false && "Windowの作成に失敗");
			return false;
		}
		windowInstance_ = std::move(win);
	}
	else
	{
		auto win = std::make_unique<FullScreen>();
		if (S_OK != win->create(instance, APP_NAME)) {
			assert(false && "Windowの作成に失敗");
			return false;
		}
		windowInstance_ = std::move(win);
	}*/
	if (S_OK != windowInstance_.create(instance, APP_NAME, 1280, 720)) {
		assert(false && "Windowの作成に失敗");
		return false;
	}

	if (!dxgiInstance_.setDisplayAdapter()) {
		assert(false && "DXGIの作成に失敗");
		return false;
	}
	if (!Device::Instance().create(dxgiInstance_)) {
		assert(false && "Deviceの作成に失敗");
		return false;
	}
	if (!commandQueueInstance_.create()) {
		assert(false && "CommandQueueの作成に失敗");
		return false;
	}
	if (!swapChainInstance_.create(dxgiInstance_, windowInstance_, commandQueueInstance_)) {
		assert(false && "SwapChainの作成に失敗");
		return false;
	}
	if (!descriptorHeapInstance_.create(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, swapChainInstance_.getDesc().BufferCount)) {
		assert(false && "DescriptorHeapの作成に失敗");
		return false;
	}
	if (!renderTargetInstance_.createBackBuffer(swapChainInstance_, descriptorHeapInstance_)) {
		assert(false && "RenderTargetの作成に失敗");
		return false;
	}
	if (!commandAllocatorInstance_[0].create(D3D12_COMMAND_LIST_TYPE_DIRECT)) {
		assert(false && "CommandAllocator1を作成に失敗");
		return false;
	}
	if (!commandAllocatorInstance_[1].create(D3D12_COMMAND_LIST_TYPE_DIRECT)) {
		assert(false && "CommandAllocator2の作成に失敗 ");
		return false;
	}
	if (!commandListInstance_.create(commandAllocatorInstance_[0])) {
		assert(false && "CommandListの作成に失敗 ");
		return false;
	}
	if (!fenceInstance_.create()) {
		assert(false && "Fenceの作成に失敗 ");
		return false;
	}

	if (!trianglePolygonInstance_.create()) {
		assert(false && "TrianglePolygonの作成に失敗");
		return false;
	}
	triangleObjectInstance_.Initialize({ .2f, 0.0f, -0.1f }, { 1.0,0.0,0.0,1 });

	if (!quadPolygonInstance_.create()) {
		assert(false && "QuadPolygonの作成に失敗");
		return false;
	}
	quadObjectInstance_.Initialize({ -.2f, 0.0f, 0.1f }, { 0.0,1.0,0.0,1});

	if (!rootSignatureInstance_.create()) {
		assert(false && "Root_Signatureの作成に失敗");
		return false;
	}
	if (!shaderInstance_.create()) {
		assert(false && "Shaderの作成に失敗");
		return false;
	}
	if (!piplineStateObjectInstance_.create(shaderInstance_, rootSignatureInstance_)) {
		assert(false && "Pipline_State_Objectの作成に失敗");
		return false;
	}

	cameraInstance_.Initialize(windowInstance_);


	if (!constantBufferDescriptorHeapInstance_.create(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 3, true)) {
		assert(false && "ConstantBufferDescriptorHeapの作成に失敗");
		return false;
	}
	if (!cameraConstantBufferInstance_.create(constantBufferDescriptorHeapInstance_, sizeof(Camera::ConstantBufferData),0)) {
		assert(false && "CameraConstantBufferの作成に失敗");
		return false;
	}

	if (!triangleConstantBufferInstance_.create(constantBufferDescriptorHeapInstance_,sizeof(Triangle::ConstBufferData),1)) {
		assert(false && "TriangleConstantBufferの作成に失敗");
		return false;
	}
	if (!quadConstantBufferInstance_.create(constantBufferDescriptorHeapInstance_, sizeof(Quad::ConstBufferData), 2)) {
		assert(false && "QuadConstantBufferの作成に失敗");
		return false;
	}
	if (!depthBufferDescriptorHeapInstance_.create(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1)) {
		assert(false && "デプスバッファ用ディスクリプタヒープの作成に失敗");
		return false;
	}
	if (!depthBufferInstance_.create(depthBufferDescriptorHeapInstance_, windowInstance_)) {
		assert(false && "デプスバッファの作成に失敗");
		return false;
	}

	return true;
}

D3D12_RESOURCE_BARRIER resourceBarrier(ID3D12Resource* resource, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to) noexcept {
	D3D12_RESOURCE_BARRIER barrier{};
	barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
	barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
	barrier.Transition.pResource = resource;
	barrier.Transition.StateBefore = from;
	barrier.Transition.StateAfter = to;
	barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

	return barrier;
}

void Application::loop() noexcept
{
	while (windowInstance_.massageloop())
	{
		cameraInstance_.Update();
		triangleObjectInstance_.Update();
		quadObjectInstance_.Update();

		const auto backBufferIndex = swapChainInstance_.get()->GetCurrentBackBufferIndex();
		
		if (frameFenceValue_[backBufferIndex] != 0) {
			fenceInstance_.wait(frameFenceValue_[backBufferIndex]);
		}

		commandAllocatorInstance_[backBufferIndex].reset();
		commandListInstance_.reset(commandAllocatorInstance_[backBufferIndex]);

		//プレゼントからレンダーターゲットに変更
		auto pToRT = resourceBarrier(renderTargetInstance_.get(backBufferIndex), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
		commandListInstance_.get()->ResourceBarrier(1, &pToRT);

		D3D12_CPU_DESCRIPTOR_HANDLE handles[] = { renderTargetInstance_.getCpuDescriptorHandle(descriptorHeapInstance_,backBufferIndex) };

		D3D12_CPU_DESCRIPTOR_HANDLE depthHandle = depthBufferInstance_.getCpuDescriptorHandle();
		commandListInstance_.get()->OMSetRenderTargets(1, handles, false, &depthHandle);

		const float clearColor[] = { 0.2f,0.2f,0.2f,1.0f };
		commandListInstance_.get()->ClearRenderTargetView(handles[0], clearColor, 0, nullptr);

		commandListInstance_.get()->ClearDepthStencilView(depthHandle,D3D12_CLEAR_FLAG_DEPTH,1.0f,0,0,nullptr);
		commandListInstance_.get()->SetGraphicsRootSignature(rootSignatureInstance_.get());

		const auto [w, h] = windowInstance_.Size();
		
		//ビューポート(描画位置とサイズの変更)
		D3D12_VIEWPORT viewport{};
		viewport.TopLeftX = 0.0f;
		viewport.TopLeftY = 0.0f;
		viewport.Width = static_cast<float>(w);
		viewport.Height = static_cast<float>(h);
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;
		commandListInstance_.get()->RSSetViewports(1, &viewport);

		//シザー矩形の設定(画面外に行ったら描画しない)
		D3D12_RECT scissorRect{};
		scissorRect.left = 0;
		scissorRect.top = 0;
		scissorRect.right = w;
		scissorRect.bottom = h;
		commandListInstance_.get()->RSSetScissorRects(1, &scissorRect);

		{
			ID3D12DescriptorHeap* p[] = { constantBufferDescriptorHeapInstance_.get() };
			commandListInstance_.get()->SetDescriptorHeaps(1, p);

			Camera::ConstantBufferData cameraData{
			DirectX::XMMatrixTranspose(cameraInstance_.view()),
			DirectX::XMMatrixTranspose(cameraInstance_.projection()),
			};

			UINT8* pCameraData{};
			cameraConstantBufferInstance_.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pCameraData));
			memcpy_s(pCameraData, sizeof(cameraData), &cameraData, sizeof(cameraData));
			cameraConstantBufferInstance_.constantBuffer()->Unmap(0, nullptr);
			commandListInstance_.get()->SetGraphicsRootDescriptorTable(0, cameraConstantBufferInstance_.getGPUDescriptorHandle());

			commandListInstance_.get()->SetPipelineState(piplineStateObjectInstance_.get());

			Triangle::ConstBufferData triangleData{
				DirectX::XMMatrixTranspose(triangleObjectInstance_.world()),
				triangleObjectInstance_.color(),
			};
			UINT8* pTriangleData{};
			triangleConstantBufferInstance_.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pTriangleData));
			memcpy_s(pTriangleData, sizeof(triangleData), &triangleData, sizeof(triangleData));
			triangleConstantBufferInstance_.constantBuffer()->Unmap(0, nullptr);
			commandListInstance_.get()->SetGraphicsRootDescriptorTable(1, triangleConstantBufferInstance_.getGPUDescriptorHandle());
			
			trianglePolygonInstance_.draw(commandListInstance_);

			Quad::ConstBufferData quadData{
				DirectX::XMMatrixTranspose(quadObjectInstance_.world()),
				quadObjectInstance_.color()
			};
			UINT8* pQuadData{};
			quadConstantBufferInstance_.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pQuadData));
			memcpy_s(pQuadData, sizeof(quadData), &quadData, sizeof(quadData));
			quadConstantBufferInstance_.constantBuffer()->Unmap(0, nullptr);
			commandListInstance_.get()->SetGraphicsRootDescriptorTable(1, quadConstantBufferInstance_.getGPUDescriptorHandle());

			quadPolygonInstance_.draw(commandListInstance_);


		}

		auto rtToP = resourceBarrier(renderTargetInstance_.get(backBufferIndex), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
		commandListInstance_.get()->ResourceBarrier(1, &rtToP);

		commandListInstance_.get()->Close();

		ID3D12CommandList* pCommandLists[] = { commandListInstance_.get() };
		commandQueueInstance_.get()->ExecuteCommandLists(_countof(pCommandLists), pCommandLists);

		swapChainInstance_.get()->Present(1, 0);

		commandQueueInstance_.get()->Signal(fenceInstance_.get(), nextFenceValue_);
		frameFenceValue_[backBufferIndex] = nextFenceValue_;
		nextFenceValue_++;
	}

	commandQueueInstance_.get()->Signal(fenceInstance_.get(), nextFenceValue_);
	fenceInstance_.wait(nextFenceValue_);
}
