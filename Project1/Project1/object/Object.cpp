#include "Object.h"


namespace game {
	void game::Object::setDrawCommand(const Command_List& commandList, UINT slot) noexcept
	{
		commandList.get()->SetGraphicsRootDescriptorTable(slot, constantBuffer_.getGPUDescriptorHandle());
	}
}

