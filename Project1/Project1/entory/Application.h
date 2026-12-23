#pragma once
#include<string_view>
#include<memory>

#include"../window/Window.h"
#include"../directx/Device.h"
#include"../directx/DXGI.h"
#include"../directx/Command_Allocator.h"
#include"../directx/Command_Queue.h"
#include"../directx/Command_List.h"
#include"../directx/Fence.h"
#include"../directx/Swap_Chain.h"
#include"../directx/Render_Target.h"
#include"../directx/Root_Signature.h"
#include"../directx/Shader.h"
#include"../directx/Pipline_State_Object.h"
#include"../directx/ConstantBuffer.h"
#include"../directx/DepthBuffer.h"

#include"../draw_resource/Triangle_Polygon.h"
#include"../draw_resource/Quad_Polygon.h"

#include"../object/Object.h"
#include"../object/Camera.h"
#include"../object/Enemy.h"
#include"../object/Player.h"

#include"../object/Game_Object_Manager.h"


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
	std::unique_ptr<Window> windowInstance_{};
	DXGI dxgiInstance_{};
	Command_Queue commandQueueInstance_{};
	Swap_Chain swapChainInstance_{};
	Render_Target renderTargetInstance_{};
	Command_Allocator commandAllocatorInstance_[2]{};
	Command_List commandListInstance_{};
	
	Fence fenceInstance_{};
	UINT64 frameFenceValue_[2]{};
	UINT64 nextFenceValue_ = 1;

	Root_Signature rootSignatureInstance_{};
	Shader shaderInstance_{};
	Pipline_State_Object piplineStateObjectInstance_{};

	std::unique_ptr<game::Camera> camera_{};

	DepthBuffer depthBufferInstance_{};
};

