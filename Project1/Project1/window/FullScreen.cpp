#include "FullScreen.h"

namespace {
	LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)noexcept {
		switch (msg)
		{
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
		case WM_KEYDOWN:
			if (wParam == VK_ESCAPE) {

				DestroyWindow(hwnd);
			}
			return 0;
		}

		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
}


HRESULT FullScreen::create(HINSTANCE hInstance, std::string_view name) noexcept
{
	MONITORINFO mi{};
	mi.cbSize = sizeof(mi);
	GetMonitorInfo(MonitorFromPoint({ 0,0 }, MONITOR_DEFAULTTOPRIMARY), &mi);

	WNDCLASS wc{};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = name.data();
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

	//ウィンドウの登録
	RegisterClass(&wc);

	//フルスクリーンのサイズを取得
	width_ = mi.rcMonitor.right - mi.rcMonitor.left;
	height_ = mi.rcMonitor.bottom - mi.rcMonitor.top;

	//ウィンドウの作成
	handle_ = CreateWindow(wc.lpszClassName, wc.lpszClassName, WS_POPUP, mi.rcMonitor.left, mi.rcMonitor.top, width_, height_, nullptr, nullptr, hInstance, nullptr);
	if (!handle_)
	{
		return E_FAIL;
	}

	//ウィンドウの表示
	ShowWindow(handle_, SW_SHOW);

	//ウィンドウを更新
	UpdateWindow(handle_);


	return S_OK;
}

bool FullScreen::massageloop() noexcept
{
	return Window::massageloop();
}

HWND FullScreen::handle() const noexcept
{
	return Window::handle();
}

std::pair<float, float> FullScreen::Size() const noexcept
{
	return Window::Size();
}
