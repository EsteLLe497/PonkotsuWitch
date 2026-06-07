#include "main.h"


namespace
{
	HINSTANCE g_instance;
	HWND g_window;
	HDC g_deviceContext;
	HGLRC g_glContext;
	bool g_shouldCloseWindow = false;

	const wchar_t WindowClassName[] = L"SummerGameWindow";

	bool CreateGameWindow()
	{
		g_instance = GetModuleHandle(nullptr);

		WNDCLASS windowClass = {};
		windowClass.style = CS_OWNDC;
		windowClass.lpfnWndProc = GameWindowProc;
		windowClass.hInstance = g_instance;
		windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
		windowClass.lpszClassName = WindowClassName;
		RegisterClass(&windowClass);

		RECT rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
		AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

		g_window = CreateWindow(
			WindowClassName,
			L"Summer Game - Windows OpenGL",
			WS_OVERLAPPEDWINDOW | WS_VISIBLE,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			rect.right - rect.left,
			rect.bottom - rect.top,
			nullptr,
			nullptr,
			g_instance,
			nullptr);

		return g_window != nullptr;
	}

	bool CreateOpenGlContext()
	{
		g_deviceContext = GetDC(g_window);

		PIXELFORMATDESCRIPTOR pixelFormat = {};
		pixelFormat.nSize = sizeof(pixelFormat);
		pixelFormat.nVersion = 1;
		pixelFormat.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
		pixelFormat.iPixelType = PFD_TYPE_RGBA;
		pixelFormat.cColorBits = 32;
		pixelFormat.cDepthBits = 24;
		pixelFormat.cStencilBits = 8;
		pixelFormat.iLayerType = PFD_MAIN_PLANE;

		int formatIndex = ChoosePixelFormat(g_deviceContext, &pixelFormat);
		if (formatIndex == 0 || !SetPixelFormat(g_deviceContext, formatIndex, &pixelFormat))
		{
			return false;
		}

		g_glContext = wglCreateContext(g_deviceContext);
		if (g_glContext == nullptr)
		{
			return false;
		}

		return wglMakeCurrent(g_deviceContext, g_glContext) == TRUE;
	}
}

LRESULT CALLBACK GameWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_CLOSE:
	case WM_DESTROY:
		g_shouldCloseWindow = true;
		PostQuitMessage(0);
		return 0;

	case WM_SIZE:
		glViewport(0, 0, LOWORD(lParam), HIWORD(lParam));
		return 0;

	default:
		return DefWindowProc(hwnd, message, wParam, lParam);
	}
}

bool ShouldCloseWindow()
{
	return g_shouldCloseWindow;
}

void PollWindowEvents()
{
	MSG message = {};
	while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
	{
		if (message.message == WM_QUIT)
		{
			g_shouldCloseWindow = true;
			continue;
		}
		TranslateMessage(&message);
		DispatchMessage(&message);
	}
}

void GraphicsHelper::Initialize()
{
	ABORT_UNLESS(CreateGameWindow(), "cannot create window");
	ABORT_UNLESS(CreateOpenGlContext(), "cannot create OpenGL context");
	ABORT_UNLESS(LoadOpenGlFunctions(), "cannot load OpenGL functions");

	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
}

void GraphicsHelper::Finalize()
{
	if (g_glContext != nullptr)
	{
		wglMakeCurrent(nullptr, nullptr);
		wglDeleteContext(g_glContext);
		g_glContext = nullptr;
	}

	if (g_window != nullptr && g_deviceContext != nullptr)
	{
		ReleaseDC(g_window, g_deviceContext);
		g_deviceContext = nullptr;
	}

	if (g_window != nullptr)
	{
		DestroyWindow(g_window);
		g_window = nullptr;
	}
}

void GraphicsHelper::SwapBuffers()
{
	::SwapBuffers(g_deviceContext);
}

void GraphicsHelper::Resize(int width, int height)
{
	glViewport(0, 0, width, height);
	glScissor(0, 0, width, height);
}

