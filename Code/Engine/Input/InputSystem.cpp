#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

#define WIN32_LEAN_AND_MEAN		
#include <windows.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

//-----------------------------------------------------------------------------------------------------
unsigned char const KEYCODE_F1 = VK_F1;
unsigned char const KEYCODE_F2 = VK_F2;
unsigned char const KEYCODE_F3 = VK_F3;
unsigned char const KEYCODE_F4 = VK_F4;
unsigned char const KEYCODE_F5 = VK_F5;
unsigned char const KEYCODE_F6 = VK_F6;
unsigned char const KEYCODE_F7 = VK_F7;
unsigned char const KEYCODE_F8 = VK_F8;
unsigned char const KEYCODE_F9 = VK_F9;
unsigned char const KEYCODE_F10 = VK_F10;
unsigned char const KEYCODE_F11 = VK_F11;
unsigned char const KEYCODE_F12 = VK_F12;
unsigned char const KEYCODE_ESC = VK_ESCAPE;
unsigned char const KEYCODE_SPACE = VK_SPACE;
unsigned char const KEYCODE_LEFT_MOUSE = VK_LBUTTON;
unsigned char const KEYCODE_RIGHT_MOUSE = VK_RBUTTON;
unsigned char const KEYCODE_SHIFT = VK_SHIFT;
unsigned char const KEYCODE_EQUAL = VK_OEM_PLUS;
unsigned char const KEYCODE_TILDE = 0xC0; //VK_OEM_3
unsigned char const KEYCODE_UPARROW = VK_UP;
unsigned char const KEYCODE_DOWNARROW = VK_DOWN;
unsigned char const KEYCODE_LEFTARROW = VK_LEFT;
unsigned char const KEYCODE_RIGHTARROW = VK_RIGHT;
unsigned char const KEYCODE_ENTER = VK_RETURN;
unsigned char const KEYCODE_BACKSPACEE = VK_BACK;
unsigned char const KEYCODE_INSERT = VK_INSERT;
unsigned char const KEYCODE_DELETE = VK_DELETE;
unsigned char const KEYCODE_HOME = VK_HOME;
unsigned char const KEYCODE_END = VK_END;
unsigned char const KEYCODE_LEFT_BRACKET = VK_OEM_4;
unsigned char const KEYCODE_RIGHT_BRACKET = VK_OEM_6;

//-----------------------------------------------------------------------------------------------------
InputSystem::InputSystem(InputConfig const& config)
	:m_config(config)
{
	for (int i = 0; i < NUM_KEYCODES; i++) {
		m_keyStates[i].m_isPressed = false;
		m_keyStates[i].m_wasPressedLastFrame = false;
	}
}

//-----------------------------------------------------------------------------------------------------
InputSystem::~InputSystem() {
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::Startup() {
	SubscribeEventCallbackFunction("KeyPressed", &InputSystem_HandleKeyPressed);
	SubscribeEventCallbackFunction("KeyRelease", &InputSystem_HandleKeyReleased);
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::Shutdown() {

}

//-----------------------------------------------------------------------------------------------------
void InputSystem::BeginFrame() {
	m_cursorState.m_privousCursorClientPosition = m_cursorState.m_cusorClientPosition;
	m_cursorState.m_cusorClientPosition = GetCursorClientPosition();
	m_cursorState.m_cusorClientDelta = m_cursorState.m_privousCursorClientPosition - m_cursorState.m_cusorClientPosition;

	switch (m_cursorState.m_currentMode)
	{
	case CursorMode::POINTER:
		while (ShowCursor(TRUE) < 0);
		m_cursorState.m_cusorClientDelta = Vec2(0,0);
		break;
	case CursorMode::FPS:
		while (ShowCursor(FALSE) >= 0);
		SetCursorToClientCenter();
		m_cursorState.m_cusorClientPosition = GetCursorClientPosition();
		break;
	default:
		ERROR_AND_DIE("Unknown cursor mode");
		break;
	}


	for (int i = 0; i < NUM_XBOX_CONTROLLERS; i++) {
		m_controllers[i].Update();
	}
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::EndFrame() {
	for (int i = 0; i < NUM_KEYCODES; i++) {
		m_keyStates[i].m_wasPressedLastFrame = m_keyStates[i].m_isPressed;
	}
}

//-----------------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustPressed(unsigned char keyCode) {
	return m_keyStates[keyCode].m_isPressed && !m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustReleased(unsigned char keyCode) {

	return !m_keyStates[keyCode].m_isPressed && m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool InputSystem::IsKeyDown(unsigned char keyCode) {
	return m_keyStates[keyCode].m_isPressed && m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool InputSystem::InputSystem_HandleKeyPressed(NamedStrings& args) {
	unsigned char keyCode = static_cast<unsigned char>(args.GetValue("KeyCode", 0));
	g_engine->m_input->m_keyStates[keyCode].m_isPressed = true;
	return false;
}

//-----------------------------------------------------------------------------------------------------
bool InputSystem::InputSystem_HandleKeyReleased(NamedStrings& args) {
	unsigned char keyCode = static_cast<unsigned char>(args.GetValue("KeyCode", 0));
	g_engine->m_input->m_keyStates[keyCode].m_isPressed = false;
	return false;
}

//-----------------------------------------------------------------------------------------------------
XboxController const& InputSystem::GetController(int controllerID){
	controllerID = GetClamped(controllerID, 0, NUM_XBOX_CONTROLLERS - 1);
	return m_controllers[controllerID];
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::SetCursorMode(CursorMode cursorMode) {
	m_cursorState.m_currentMode = cursorMode;
}

//-----------------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorClientDelta() const {
	return m_cursorState.m_cusorClientDelta;
}

//-----------------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorClientPosition() const {
	HWND windowHandle = static_cast<HWND>(g_engine->m_window->m_windowHandle);

	POINT cursorCoords;
	GetCursorPos(&cursorCoords);
	ScreenToClient(windowHandle, &cursorCoords);
	
	return Vec2(static_cast<float>(cursorCoords.x), static_cast<float>(cursorCoords.y));
}

//-----------------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorNormalizedPosition() const {
	HWND windowHandle = static_cast<HWND>(g_engine->m_window->m_windowHandle);
	POINT cursorCoords;
	RECT clientRect;
	GetCursorPos(&cursorCoords);
	ScreenToClient(windowHandle, &cursorCoords);
	GetClientRect(windowHandle, &clientRect);
	float normalizedCursorX = static_cast<float>(cursorCoords.x) / static_cast<float>(clientRect.right);
	float normalizedCursorY = static_cast<float>(cursorCoords.y) / static_cast<float>(clientRect.bottom);

	return Vec2(normalizedCursorX, 1.f - normalizedCursorY);
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::SetCursorToClientCenter() const {
	HWND windowHandle = static_cast<HWND>(g_engine->m_window->m_windowHandle);
	RECT rect;
	GetClientRect(windowHandle, &rect);

	POINT center = { (rect.right - rect.left) / 2, (rect.bottom - rect.top) / 2 };
	ClientToScreen(windowHandle, &center);

	SetCursorPos(center.x, center.y);
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::SetFlydigiAdaptiveTrigger(
	int leftTriggerMode, int ltp1, int ltp2, int ltp3, int ltp4,
	int rightTriggerMode, int rtp1, int rtp2, int rtp3, int rtp4,
	int sendPort
) {
#ifdef _WIN32
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);
	SOCKET sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
#else
	int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
#endif

	if (sockfd < 0) { return; }

	struct sockaddr_in servaddr;
	memset(&servaddr, 0, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons((u_short)sendPort);
#ifdef _WIN32
	InetPtonA(AF_INET, "127.0.0.1", &servaddr.sin_addr);
#else
	inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);
#endif
	const char* message = Stringf(
		"{\"instructions\":[{\"type\":1,\"parameters\":[0,1,19,\"%d\",\"%d\",\"%d\",\"%d\",\"%d\"]},{\"type\":1,\"parameters\":[0,2,19,\"%d\",\"%d\",\"%d\",\"%d\",\"%d\"]},{\"type\":0,\"parameters\":null},{\"type\":0,\"parameters\":null}]}",
		leftTriggerMode, ltp1, ltp2, ltp3, ltp4,
		rightTriggerMode, rtp1, rtp2, rtp3, rtp4
	).data();
	sendto(sockfd, message, (int)strlen(message), 0, (const struct sockaddr*)&servaddr, sizeof(servaddr));

#ifdef _WIN32
	closesocket(sockfd);
	WSACleanup();
#else
	close(sockfd);
#endif
}