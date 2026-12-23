#pragma once
#include"Object.h"

namespace game {
	class Game_Object : public Object
	{
	public:
		Game_Object() = default;
		Game_Object(UINT64 parent) : parent_(parent) {};

		virtual ~Game_Object() = default;

	public:
		virtual void Initialize()noexcept override;

		virtual void Update()noexcept override;

		virtual void setDrawCommand(const Command_List& commandList, UINT slot)noexcept override;

	public:

		virtual void createDrawBuffer()noexcept override;

		virtual void updateDrawBuffer()noexcept override;

	public:

		virtual void OnHit()noexcept {};

		[[nodiscard]] virtual UINT64 hittargetTypeId()noexcept { return {}; };

	public:

		void setHandle(UINT64 handle)noexcept;

		[[nodiscard]] UINT64 handle()const noexcept;

		void set(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT3 rot, DirectX::XMFLOAT3 scale, DirectX::XMFLOAT4	 color, UINT64 shapeId)noexcept;

		[[nodiscard]] DirectX::XMMATRIX world()const noexcept;

		[[nodiscard]] DirectX::XMFLOAT4 color()const noexcept;

		[[nodiscard]] float radius() noexcept { return radius_; };

	protected:
		DirectX::XMMATRIX world_ = DirectX::XMMatrixIdentity();
		DirectX::XMFLOAT4 color_ = DirectX::XMFLOAT4(1.0, 1.0, 1.0, 1.0);
		UINT64 shapeId_{};
		UINT64 handle_{};
		UINT64 parent_{};
		UINT64 radius_{};
	};
}