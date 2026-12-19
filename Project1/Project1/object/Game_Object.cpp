#include "Game_Object.h"
#include"../draw_resource/ShapeContainer.h"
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
		ShapeContainer::Instance().draw(commandList,shapeId_);
	}

	void Game_Object::createDrawBuffer()noexcept {
		if (!constantBuffer_.create(sizeof(ConstBufferData))) {
			assert(false && "GameObjectコンスタントバッファの作成に失敗");
		}
	}


}