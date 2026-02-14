#include "Engine/Window/Window.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/IntVec2.hpp"

#define WIN32_LEAN_AND_MEAN		
#include <Windows.h>

//-----------------------------------------------------------------------------------------------
Window::Window(WindowConfig const& config)
	: m_config(config)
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
Vec2 Window::GetNormalizedMouseUV() {
	HWND windowHandle = static_cast<HWND>(m_windowHandle);
	POINT cursorCoords;
	RECT clientRect;
	GetCursorPos(&cursorCoords);
	ScreenToClient(windowHandle, &cursorCoords);
	GetClientRect(windowHandle, &clientRect);
	float cursorX = static_cast<float>(cursorCoords.x) / static_cast<float>(clientRect.right);
	float cursorY = static_cast<float>(cursorCoords.y) / static_cast<float>(clientRect.bottom);
	
	return Vec2(cursorX, 1.f-cursorY);
}

//-----------------------------------------------------------------------------------------------
void* Window::GetHwnd() const
{
	return m_windowHandle;
}

//-----------------------------------------------------------------------------------------------
IntVec2 Window::GetClientDimensions() const
{
	HWND windowHandle = static_cast<HWND>(m_windowHandle);
	RECT clientRect;
	GetClientRect(windowHandle, &clientRect);
	int clientWidth = clientRect.right - clientRect.left;
	int clientHeight = clientRect.bottom - clientRect.top;
	return IntVec2(clientWidth, clientHeight);
}

//-----------------------------------------------------------------------------------------------
std::string Window::GetClipboardText() const
{
	if (!IsClipboardFormatAvailable(CF_TEXT)) {
		return "";
	}
	
	std::string clipboardText;
	if (!OpenClipboard(static_cast<HWND>(m_windowHandle))) {
		return "";
	}

	HANDLE clipboardDataHandle = GetClipboardData(CF_TEXT);

	if (clipboardDataHandle != NULL) {
		if (clipboardDataHandle != NULL) {
			char* clipboardData = static_cast<char*>(GlobalLock(clipboardDataHandle));
			if (clipboardData != NULL) {
				clipboardText = clipboardData;
				GlobalUnlock(clipboardDataHandle);
			}
		}
	}
	CloseClipboard();

	return clipboardText;
}

//-----------------------------------------------------------------------------------------------
// Handles Windows (Win32) messages/events; i.e. the OS is trying to tell us something happened.
// This function is called back by Windows whenever we tell it to (by calling DispatchMessage).
//
// #SD1ToDo: Eventually, we will move this function to a more appropriate place (Engine/Window/Window.cpp) later on...
//
LRESULT CALLBACK WindowsMessageHandlingProcedure(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
{
	switch (wmMessageCode)
	{
		// Raw translated character event (case-sensitive, translated by keyboard layout, respecting modifiers like Shift, etc.)
		case WM_CHAR: {
			EventArgs args;
			args.SetValue("CharCode", Stringf("%d", (unsigned char)wParam));
			FireEvent("CharInput", args);
			break;
		}

		// App close requested via "X" button, or right-click "Close Window" on task bar, or "Close" from system menu, or Alt-F4
		case WM_CLOSE:
		{
			FireEvent("quit");
			return 0;
			// "Consumes" this message (tells Windows "okay, we handled it")
		}

		// Raw physical keyboard "key-was-just-depressed" event (case-insensitive, not translated)
		case WM_KEYDOWN:
		{
			//Detect Ctrl+V for paste event
			bool ctrlDown = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
			if (ctrlDown && (wParam == 'V' || wParam == 'v' || wParam == 0x56))
			{
				FireEvent("ClipboardPaste");
				if (g_engine && g_engine->m_devConsole) {
				}
				break;
			}

			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)wParam));
			FireEvent("KeyPressed", args);
			break;
		}

		// Raw physical keyboard "key-was-just-released" event (case-insensitive, not translated)
		case WM_KEYUP:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)wParam));
			FireEvent("KeyRelease", args);
			break;
		}

		case WM_LBUTTONDOWN:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)KEYCODE_LEFT_MOUSE));
			FireEvent("KeyPressed", args);
			break;
		}

		case WM_LBUTTONUP:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)KEYCODE_LEFT_MOUSE));
			FireEvent("KeyRelease", args);
			break;
		}

		case WM_RBUTTONDOWN:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)KEYCODE_RIGHT_MOUSE));
			FireEvent("KeyPressed", args);
			break;
		}

		case WM_RBUTTONUP:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)KEYCODE_RIGHT_MOUSE));
			FireEvent("KeyRelease", args);
			break;
		}
	}

	// Send back to Windows any unhandled/unconsumed messages we want other apps to see (e.g. play/pause in music apps, etc.)
	return DefWindowProc(windowHandle, wmMessageCode, wParam, lParam);
}

//-----------------------------------------------------------------------------------------------
void Window::CreateOSWindow()
{
	HINSTANCE applicationInstanceHandle = GetModuleHandle(NULL);
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

	// Define a window style/class
	WNDCLASSEX windowClassDescription;
	memset(&windowClassDescription, 0, sizeof(windowClassDescription));
	windowClassDescription.cbSize = sizeof(windowClassDescription);
	windowClassDescription.style = CS_OWNDC; // Redraw on move, request own Display Context
	windowClassDescription.lpfnWndProc = static_cast<WNDPROC>(WindowsMessageHandlingProcedure); // Register our Windows message-handling function
	windowClassDescription.hInstance = applicationInstanceHandle;
	windowClassDescription.hIcon = NULL;
	windowClassDescription.hCursor = NULL;
	windowClassDescription.lpszClassName = TEXT("Simple Window Class");
	RegisterClassEx(&windowClassDescription);

	// #SD1ToDo: Add support for full screen mode (requires different window style flags than windowed mode)
	DWORD const windowStyleFlags = WS_CAPTION | WS_BORDER | WS_SYSMENU | WS_OVERLAPPED;
	DWORD const windowStyleExFlags = WS_EX_APPWINDOW;

	// Get desktop rect, dimensions, aspect
	RECT desktopRect;
	HWND desktopWindowHandle = GetDesktopWindow();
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

	WCHAR windowTitle[1024];
	MultiByteToWideChar(GetACP(), 0, m_config.m_windowTitle.c_str(), -1, windowTitle, sizeof(windowTitle) / sizeof(windowTitle[0]));
	HWND hwnd = CreateWindowEx(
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

	ShowWindow(hwnd, SW_SHOW);
	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	m_windowHandle = hwnd;
	m_displayDeviceContext = GetDC(reinterpret_cast<HWND>(m_windowHandle));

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