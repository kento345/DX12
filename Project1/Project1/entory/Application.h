#pragma once
#include<string_view>

#include"../window/Window.h"
#include"../directx/Device.h"
#include"../directx/DXGI.h"
#include"../directx/Command_Allocator.h"
#include"../directx/Command_Queue.h"
#include"../directx/Command_List.h"
#include"../directx/Descriptor_Heap.h"
#include"../directx/Fence.h"
#include"../directx/Swap_Chain.h"
#include"../directx/Render_Target.h"
#include"../directx/Root_Signature.h"
#include"../directx/Shader.h"
#include"../directx/Pipline_State_Object.h"
#include"../draw_resource/Triangle_Polygon.h"

namespace {
	constexpr std::string_view APP_NAME = "MyApp";
}

class Application final
{
public:
	Application() = default;
	
	~Application() = default;
    
public:
	[[nodiscard]] bool initialize(HINSTANCE instance)noexcept;

	void loop()noexcept;


private:
	Window windowInstance_{}; //ウィンドウインスタンス
	DXGI dxgiInstance_{};
	Device deviceInstance_{};
	Command_Queue commandQueueInstance_{};
	Swap_Chain swapChainInstance_{};
	Descriptor_Heap descriptorHeapInstance_{};
	Render_Target renderTargetInstance_{};
	Command_Allocator commandAllocatorInstance_[2]{};
	Command_List commandListInstance_{};
	
	Fence fenceInstance_{};
	UINT64 frameFenceValue_[2]{};
	UINT64 nextFenceValue_ = 1;

	Root_Signature rootSignatureInstance_{};
	Shader shaderInstance_{};
	Pipline_State_Object piplineStateObjectInstance_{};
	Triangle_Polygon trianglePolygonInstance_{};
};

