#pragma once
#include<d3d12.h>
#include<dxgi1_4.h>
#include<wrl/client.h>

class DXGI final
{
public:
	DXGI() = default;
	
	~DXGI() = default;


public:

	[[nodiscard]] bool setDisplayAdapter()noexcept;

	[[nodiscard]] IDXGIFactory4* GetFactory()const noexcept;

	[[nodiscard]] IDXGIAdapter1* GetAdapter()const noexcept;

private:
	Microsoft::WRL::ComPtr<IDXGIFactory4> factory_{};
	Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter_{};
};

