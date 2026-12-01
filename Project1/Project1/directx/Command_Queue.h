#pragma once

#include"Device.h"

class Command_Queue final
{
public:
	Command_Queue() = default;
	
	~Command_Queue() = default;

public:

	[[nodiscard]] bool create(const Device& device)noexcept;

	[[nodiscard]] ID3D12CommandQueue* get()const noexcept;

private:
	Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue_{};
};

