#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"

#define WIN32_LEAN_AND_MEAN		
#include <windows.h>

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
unsigned char const KEYCODE_UPARROW = VK_UP;
unsigned char const KEYCODE_DOWNARROW = VK_DOWN;
unsigned char const KEYCODE_LEFTARROW = VK_LEFT;
unsigned char const KEYCODE_RIGHTARROW = VK_RIGHT;
unsigned char const KEYCODE_SPACE = VK_SPACE;
unsigned char const KEYCODE_ENTER = VK_RETURN;
unsigned char const KEYCODE_BACKSPACEE = VK_BACK;
unsigned char const KEYCODE_LEFT_MOUSE = VK_LBUTTON;
unsigned char const KEYCODE_RIGHT_MOUSE = VK_RBUTTON;
unsigned char const KEYCODE_SHIFT = VK_SHIFT;
unsigned char const KEYCODE_EQUAL = VK_OEM_PLUS;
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
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::Shutdown() {

}

//-----------------------------------------------------------------------------------------------------
void InputSystem::BeginFrame() {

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
void InputSystem::HandleKeyPressed(unsigned char keyCode) {
	m_keyStates[keyCode].m_isPressed = true;
}

//-----------------------------------------------------------------------------------------------------
void InputSystem::HandleKeyReleased(unsigned char keyCode) {
	m_keyStates[keyCode].m_isPressed = false;
}

//-----------------------------------------------------------------------------------------------------
XboxController const& InputSystem::GetController(int controllerID){
	controllerID = GetClamped(controllerID, 0, NUM_XBOX_CONTROLLERS - 1);
	return m_controllers[controllerID];
}
