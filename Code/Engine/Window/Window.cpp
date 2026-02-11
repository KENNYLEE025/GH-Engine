#pragma comment(lib, "opengl32.lib")
#include "Engine/Window/Window.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/Vec2.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

//-----------------------------------------------------------------------------------------------
Window::Window(WindowConfig const& config)
	:m_config(config)
{

}

//-----------------------------------------------------------------------------------------------
Window::~Window()
{

}

//-----------------------------------------------------------------------------------------------
void Window::Startup()
{
	CreateOSWindow();
}

//-----------------------------------------------------------------------------------------------
void Window::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void Window::BeginFrame()
{
	RunMessagePump();
}

//-----------------------------------------------------------------------------------------------
void Window::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void* Window::GetHwnd() const
{
	return m_windowHandle;
}

//-----------------------------------------------------------------------------------------------
IntVec2 Window::GetClientDimensions() const
{
	return m_windowDimensions;
}

//-----------------------------------------------------------------------------------------------
LRESULT CALLBACK WindowsMessageHandlingProcedure(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
{
	// Handles Windows (Win32) messages/events; i.e. the OS is trying to tell us something happened.
	// This function is called back by Windows whenever we tell it to (by calling DispatchMessage).

	switch (wmMessageCode)
	{
		// App close requested via "X" button, or right-click "Close Window" on task bar, or "Close" from system menu, or Alt-F4
		case WM_CLOSE:
		{

			FireEvent("Quit");
			//ERROR_AND_DIE("X-Out of the app is not currently supported - this is just a placeholder to close the program");
			//return 0; // "Consumes" this message (tells Windows "okay, we handled it")
		}

		// --- Keyboard Inputs ---
		// Raw physical keyboard "key-was-just-depressed" event (case-insensitive, not translated)
		case WM_KEYDOWN:
		{
            // Replace this line:
            // args.SetValue("KeyCode", (unsigned char)wParam);

            // With this:
			EventArgs args;
            args.SetValue("KeyCode", std::to_string((unsigned char)wParam));
			g_engine->m_events->FireEvent("KeyPressed", args);
			return 0;
			// unsigned char keyCode = (unsigned char)wParam;
			// g_engine->m_input->HandleKeyPressed(keyCode);
			// break;
		}

		// Raw physical keyboard "key-was-just-released" event (case-insensitive, not translated)
		case WM_KEYUP:
		{
			EventArgs args;
			args.SetValue("KeyCode", std::to_string((unsigned char)wParam));
			g_engine->m_events->FireEvent("KeyReleased", args);
			return 0;
			// unsigned char keyCode = (unsigned char)wParam;
			// g_engine->m_input->HandleKeyReleased(keyCode);
			// break;
		}

		// --- Mouse Inputs ---
		case WM_LBUTTONDOWN:	// Like WM_KETYDOWN but for Left Mouse Button
		{
			if (g_engine->m_input)
			{
				g_engine->m_input->HandleKeyPressed(KEYCODE_LEFT_MOUSE_BUTTON);
			}
			return 0;	// "Consumes" this message (tells Windows "okay, we handled it")
		}

		case WM_LBUTTONUP:	// Like WM_KETYDOWN but for Left Mouse Button
		{
			if (g_engine->m_input)
			{
				g_engine->m_input->HandleKeyReleased(KEYCODE_LEFT_MOUSE_BUTTON);
			}
			return 0;	// "Consumes" this message (tells Windows "okay, we handled it")
		}

		case WM_RBUTTONDOWN:	// Like WM_KETYDOWN but for Left Mouse Button
		{
			if (g_engine->m_input)
			{
				g_engine->m_input->HandleKeyPressed(KEYCODE_RIGHT_MOUSE_BUTTON);
			}
			return 0;	// "Consumes" this message (tells Windows "okay, we handled it")
		}

		case WM_RBUTTONUP:	// Like WM_KETYDOWN but for Left Mouse Button
		{
			if (g_engine->m_input)
			{
				g_engine->m_input->HandleKeyReleased(KEYCODE_RIGHT_MOUSE_BUTTON);
			}
			return 0;	// "Consumes" this message (tells Windows "okay, we handled it")
		}

		case WM_MBUTTONDOWN:	// Like WM_KETYDOWN but for Left Mouse Button
		{
			if (g_engine->m_input)
			{
				g_engine->m_input->HandleKeyPressed(KEYCODE_MIDDLE_MOUSE_BUTTON);
			}
			return 0;	// "Consumes" this message (tells Windows "okay, we handled it")
		}

		case WM_MBUTTONUP:	// Like WM_KETYDOWN but for Left Mouse Button
		{
			if (g_engine->m_input)
			{
				g_engine->m_input->HandleKeyReleased(KEYCODE_MIDDLE_MOUSE_BUTTON);
			}
			return 0;	// "Consumes" this message (tells Windows "okay, we handled it")
		}
	}

	// Send back to Windows any unhandled/unconsumed messages we want other apps to see (e.g. play/pause in music apps, etc.)
	return DefWindowProc(windowHandle, wmMessageCode, wParam, lParam);
}

//-----------------------------------------------------------------------------------------------
void Window::CreateOSWindow()
{
	HMODULE applicationInstanceHandle = ::GetModuleHandle(NULL);

	::SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

	// Define a window style/class
	WNDCLASSEX windowClassDescription;
	memset(&windowClassDescription, 0, sizeof(windowClassDescription));
	windowClassDescription.cbSize = sizeof(windowClassDescription);
	windowClassDescription.style = CS_OWNDC; // Redraw on move, request own Display Context
	windowClassDescription.lpfnWndProc = static_cast<WNDPROC>(WindowsMessageHandlingProcedure); // Register our Windows message-handling function
	windowClassDescription.hInstance = ::GetModuleHandle(NULL);
	windowClassDescription.hIcon = NULL;
	windowClassDescription.hCursor = NULL;
	windowClassDescription.lpszClassName = TEXT("Simple Window Class");
	RegisterClassEx(&windowClassDescription);

	// #SD1ToDo: Add support for fullscreen mode (requires different window style flags than windowed mode)
	DWORD const windowStyleFlags = WS_CAPTION | WS_BORDER | WS_THICKFRAME | WS_SYSMENU | WS_OVERLAPPED;
	DWORD const windowStyleExFlags = WS_EX_APPWINDOW;

	// Get desktop rect, dimensions, aspect
	RECT desktopRect;
	HWND desktopWindowHandle = ::GetDesktopWindow();
	GetClientRect(desktopWindowHandle, &desktopRect);
	float desktopWidth = (float)(desktopRect.right - desktopRect.left);
	float desktopHeight = (float)(desktopRect.bottom - desktopRect.top);
	float desktopAspect = desktopWidth / desktopHeight;

	// Calculate maximum client size (as some % of desktop size)
	constexpr float maxClientFractionOfDesktop = 0.90f;
	float clientWidth = desktopWidth * maxClientFractionOfDesktop;
	float clientHeight = desktopHeight * maxClientFractionOfDesktop;
	if (m_config.m_clientAspect > desktopAspect)
	{
		// Client window has a wider aspect than desktop; shrink client height to match its width
		clientHeight = clientWidth / m_config.m_clientAspect;
	}
	else
	{
		// Client window has a taller aspect than desktop; shrink client width to match its height
		clientWidth = clientHeight * m_config.m_clientAspect;
	}

	// Calculate client rect bounds by centering the client area
	float clientMarginX = 0.5f * (desktopWidth - clientWidth);
	float clientMarginY = 0.5f * (desktopHeight - clientHeight);
	RECT clientRect;
	clientRect.left = (int)clientMarginX;
	clientRect.right = clientRect.left + (int)clientWidth;
	clientRect.top = (int)clientMarginY;
	clientRect.bottom = clientRect.top + (int)clientHeight;

	// Calculate the outer dimensions of the physical window, including frame et. al.
	RECT windowRect = clientRect;
	AdjustWindowRectEx(&windowRect, windowStyleFlags, FALSE, windowStyleExFlags);

	m_windowDimensions.x = clientRect.right - clientRect.left;
	m_windowDimensions.y = clientRect.bottom - clientRect.top;

	WCHAR windowTitle[1024];
	MultiByteToWideChar(GetACP(), 0, m_config.m_windowTitle.c_str(), -1, windowTitle, sizeof(windowTitle) / sizeof(windowTitle[0]));
	m_windowHandle = CreateWindowEx(
		windowStyleExFlags,
		windowClassDescription.lpszClassName,
		windowTitle,
		windowStyleFlags,
		windowRect.left,
		windowRect.top,
		windowRect.right - windowRect.left,
		windowRect.bottom - windowRect.top,
		NULL,
		NULL,
		(HINSTANCE)applicationInstanceHandle,
		NULL);

	HWND hWnd = static_cast<HWND>(m_windowHandle);
	ShowWindow(hWnd, SW_SHOW);
	SetForegroundWindow(hWnd);		
	SetFocus(hWnd);

	m_displayDeviceContext = GetDC(hWnd);

	HCURSOR cursor = LoadCursor(NULL, IDC_ARROW);
	SetCursor(cursor);
}


//-----------------------------------------------------------------------------------------------
// Processes all Windows messages (WM_xxx) for this app that have queued up since last frame.
// For each message in the queue, our WindowsMessageHandlingProcedure (or "WinProc") function
//	is called, telling us what happened (key up/down, minimized/restored, gained/lost focus, etc.)
void Window::RunMessagePump()
{
	MSG queuedMessage;
	for (;; )
	{
		BOOL const wasMessagePresent = PeekMessage(&queuedMessage, NULL, 0, 0, PM_REMOVE);
		if (!wasMessagePresent)
		{
			break;
		}

		TranslateMessage(&queuedMessage);
		DispatchMessage(&queuedMessage); // This tells Windows to call our "WindowsMessageHandlingProcedure" (a.k.a. "WinProc") function
	}
}

//-----------------------------------------------------------------------------------------------
// Returns the mouse cursor's current position relative to the interior client area of our 
// window, in normalized UV coordinates -- (0,0) is bottom left, (1,1) is top-right
Vec2 Window::GetNormalizedMouseUV() const
{
	HWND windowHandle = static_cast<HWND>(m_windowHandle);
	POINT cursorCoords;
	RECT clientRect;
	::GetCursorPos(&cursorCoords);
	::ScreenToClient(windowHandle, &cursorCoords);
	::GetClientRect(windowHandle, &clientRect);

	float cursorX = static_cast<float>(cursorCoords.x) / static_cast<float>(clientRect.right);	
	float cursorY = static_cast<float>(cursorCoords.y) / static_cast<float>(clientRect.bottom);
	return Vec2(cursorX, 1.f - cursorY);
}