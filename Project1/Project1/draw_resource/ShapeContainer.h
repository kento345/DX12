#pragma once

#include"TemplatePolygon.h"
#include"../util.h"
#include<unordered_map>
#include<memory>

class ShapeContainer final
{
public:
	static ShapeContainer& Instance()noexcept {
		static ShapeContainer instance;
		return instance;
	}

public:

	template<class T>
	[[nodiscard]] UINT64 create()noexcept {
		const auto id = id::get<T> ();
		if (shapes_.find(id) != shapes_.end()) {
			return id;
		}

		auto p = std::make_unique<T>();
		if (!p->create()) {
			assert(false && "形状の生成に失敗");;
		    return 0;
		}
		shapes_.emplace(id, std::move(p));
		return id;
	}

	void draw(const Command_List& commandList, UINT64 id)noexcept;

private:

	ShapeContainer() = default;

	~ShapeContainer() = default;


	ShapeContainer(const ShapeContainer&) = delete;
	ShapeContainer& operator=(const ShapeContainer&) = delete;
	ShapeContainer(ShapeContainer&&) = delete;
	ShapeContainer& operator=(ShapeContainer&&) = delete;

protected:
	std::unordered_map < UINT64, std::unique_ptr<TemplatePolygon>> shapes_{};
};

