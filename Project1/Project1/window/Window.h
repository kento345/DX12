#pragma once
#include<Windows.h>
#include<string_view>
#include<vector>

class Window 	
{
public:
	Window() = default;
	
    virtual ~Window() = default;

public:

	[[nodiscard]] HRESULT create(HINSTANCE hInstance, std::string_view name, int width = 0, int height = 0)noexcept;

	/// <summary>
	/// メッセージループ
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] virtual bool massageloop() noexcept;

	/// <summary>
	/// ハンドル取得
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] virtual HWND handle()const noexcept;

	/// <summary>
	/// サイズ取得
	/// </summary>
	/// <returns>{width, height}</returns>
	[[nodiscard]] virtual std::pair<int,int> Size()const noexcept;

private	:
	HWND handle_{};
	int height_ {};
	int	width_  {};
};

