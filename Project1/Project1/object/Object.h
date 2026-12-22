#pragma once
#include<DirectXMath.h>

#include"../directx/ConstantBuffer.h"
#include"../directx/Command_List.h"
#include"../util.h"

namespace game {
	class Object
	{
	public:

		Object() = default;

		virtual ~Object() = default;

	public:

		virtual void Initialize() noexcept {}

		// オブジェクトの更新処理
		virtual void Update() noexcept {}

		virtual void setDrawCommand(const Command_List& commandList, UINT slot)noexcept;

	public:
		virtual void createDrawBuffer()noexcept = 0;

		virtual void updateDrawBuffer()noexcept = 0;

	public:
		[[nodiscard]] UINT64 typeId()const noexcept {
			return typeId_;
		}

		void setTypeId(UINT64 id)noexcept {
			typeId_ = id;
		}

	protected:
		template <class T>
		void updateConstantBuffer(const T& data) noexcept {
			std::byte* dst{};
			constantBuffer_.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&dst));
			memcpy_s(dst, sizeof(T), &data, sizeof(T));
			constantBuffer_.constantBuffer()->Unmap(0, nullptr);
		};

	protected:
		ConstantBuffer constantBuffer_{};
		UINT64 typeId_{};
	};
}