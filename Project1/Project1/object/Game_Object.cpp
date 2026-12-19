#include "Game_Object.h"
#include"../draw_resource/"
#include<cmath>

namespace {
	struct ConstBufferData {
		DirectX::XMMATRIX world_{};  /// ワールド行列
		DirectX::XMFLOAT4 color_{};  /// カラー(RGBA)
	};
}

namespace game {
	void Game_Object::Initialize() noexcept {
		createDrawBuffer();
	}

	void Game_Object::setDrawCommand(const Command_List& commandList, UINT slot)noexcept {
		Object::setDrawCommand(commandList, slot);
		
	}
}