#include <DX3D/Window/Window.h>
#include <Windows.h>
#include <stdexcept>

// 종료 메시지를 처리하는 윈도우 프로시저 함수
static LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CLOSE:
	{
		PostQuitMessage(0);
		break;
	}
	default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	return 0;
}

dx3d::Window::Window(): Base()
{
	auto registerWindowClassFunction = []()
		{
			WNDCLASSEX wc{};
			wc.cbSize = sizeof(WNDCLASSEX);
			wc.lpszClassName = L"DX3DWindow";
			//wc.lpfnWndProc = DefWindowProc;
			wc.lpfnWndProc = &WindowProcedure;
			return RegisterClassEx(&wc);
		};

	// 두 번 이상 호출되지 않도록, 람다 함수를 std::invoke로 호출하여 반환된 클래스 ID를 static 변수에 저장
	// 이로써 같은 클래스 아이디를 재사용할 수 있도록 보장
	static const auto windowClassId = std::invoke(registerWindowClassFunction);

	if (!windowClassId)
	{
		throw std::runtime_error("RegisterClassEx failed");
	}

	RECT rc{ 0, 0, 1280, 720 };
	AdjustWindowRect(&rc, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, false);

	m_handle = 
		CreateWindowEx(
		NULL,
		MAKEINTATOM(windowClassId),
		L"PardCode | C++ 3D Game Tutorial Series",
		WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
		CW_USEDEFAULT, CW_USEDEFAULT,
		rc.right - rc.left, rc.bottom - rc.top,
		NULL, NULL, NULL, NULL
		);

	if (!m_handle)
	{
		throw std::runtime_error("CreateWindowEx failed");
	}

	ShowWindow(static_cast<HWND>(m_handle), SW_SHOW);
}

dx3d::Window::~Window()
{
	DestroyWindow(static_cast<HWND>(m_handle));
}
