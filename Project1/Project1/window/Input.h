#pragma once

#include<Windows.h>
#include<cstdint>

class Input final
{
public:

	static Input& Instance()noexcept {
		static Input instance;
		return instance;
	}

	[[nodiscard]] bool getKey(uint16_t sKey)const noexcept;

	//[[nodiscard]] bool 

	void updateKeyState(void* pState)noexcept;

private:

	Input() = default;
	
	~Input() = default;

private:
	byte keyState_[256];
};

