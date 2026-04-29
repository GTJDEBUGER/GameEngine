#include "Engine/Input/XboxController.hpp"

#define WIN32_LEAN_AND_MEAN		
#include <windows.h>
#include <Xinput.h>
#pragma comment(lib, "xinput")

//-----------------------------------------------------------------------------------------------------
XboxController::XboxController(int id) {
	m_id = id;
	for (int i = 0; i < XboxButtonID::NUM; i++) {
		m_buttons[i].m_wasPressedLastFrame = false;
		m_buttons[i].m_isPressed = false;
	}
}

//-----------------------------------------------------------------------------------------------------
XboxController::~XboxController() {

}

//-----------------------------------------------------------------------------------------------------
bool XboxController::IsConnected() const{
	return m_isConnected;
}

//-----------------------------------------------------------------------------------------------------
int XboxController::GetControllerID() const {
	return m_id;
}

//-----------------------------------------------------------------------------------------------------
AnalogJoystick const& XboxController::GetLeftStick() const {
	return m_leftStick;
}

//-----------------------------------------------------------------------------------------------------
AnalogJoystick const& XboxController::GetRightStick() const {
	return m_rightStick;
}

//-----------------------------------------------------------------------------------------------------
float XboxController::GetLeftTrigger() const {
	return m_leftTrigger;
}

//-----------------------------------------------------------------------------------------------------
float XboxController::GetRightTrigger() const {
	return m_rightTrigger;
}

//-----------------------------------------------------------------------------------------------------
KeyButtonState const& XboxController::GetButton(XboxButtonID buttonID) const {
	return m_buttons[buttonID];
}

//-----------------------------------------------------------------------------------------------------
bool XboxController::IsButtonDown(XboxButtonID buttonID) const {
	return m_buttons[buttonID].m_isPressed && m_buttons[buttonID].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool XboxController::WasButtonJustPressed(XboxButtonID buttonID) const {
	return m_buttons[buttonID].m_isPressed && !m_buttons[buttonID].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool XboxController::WasButtonJustReleased(XboxButtonID buttonID) const {
	return !m_buttons[buttonID].m_isPressed && m_buttons[buttonID].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
void XboxController::SetVibration(float leftMotor, float rightMotor) const {
	if (!m_isConnected) {
		return;
	}

	if (leftMotor < 0.f) leftMotor = 0.f;
	if (leftMotor > 1.f) leftMotor = 1.f;
	if (rightMotor < 0.f) rightMotor = 0.f;
	if (rightMotor > 1.f) rightMotor = 1.f;

	XINPUT_VIBRATION vibration = {};

	vibration.wLeftMotorSpeed = static_cast<WORD>(leftMotor * 65535.f);
	vibration.wRightMotorSpeed = static_cast<WORD>(rightMotor * 65535.f);

	XInputSetState(m_id, &vibration);
}

//-----------------------------------------------------------------------------------------------------
void XboxController::Update() {
	for (int i = 0; i < XboxButtonID::NUM; i++) {
		m_buttons[i].m_wasPressedLastFrame = m_buttons[i].m_isPressed;
		m_buttons[i].m_isPressed = false;
	}

	XINPUT_STATE xboxControllerState = {};
	DWORD result = XInputGetState(m_id, &xboxControllerState);
	if (result == ERROR_SUCCESS)
	{
		m_isConnected = true;

		UpdateJoyStick(m_leftStick, xboxControllerState.Gamepad.sThumbLX,
									xboxControllerState.Gamepad.sThumbLY);
		UpdateJoyStick(m_rightStick, xboxControllerState.Gamepad.sThumbRX,
									 xboxControllerState.Gamepad.sThumbRY);
		UpdateTrigger(m_leftTrigger, xboxControllerState.Gamepad.bLeftTrigger);
		UpdateTrigger(m_rightTrigger, xboxControllerState.Gamepad.bRightTrigger);
		
		UpdateButton(XboxButtonID::GAMEPAD_DPAD_UP, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_UP);
		UpdateButton(XboxButtonID::GAMEPAD_DPAD_DOWN, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_DOWN);
		UpdateButton(XboxButtonID::GAMEPAD_DPAD_LEFT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_LEFT);
		UpdateButton(XboxButtonID::GAMEPAD_DPAD_RIGHT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_RIGHT);
		UpdateButton(XboxButtonID::GAMEPAD_START, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_START);
		UpdateButton(XboxButtonID::GAMEPAD_BACK, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_BACK);
		UpdateButton(XboxButtonID::GAMEPAD_LEFT_THUMB, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_THUMB);
		UpdateButton(XboxButtonID::GAMEPAD_RIGHT_THUMB, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_THUMB);
		UpdateButton(XboxButtonID::GAMEPAD_LEFT_SHOULDER, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_SHOULDER);
		UpdateButton(XboxButtonID::GAMEPAD_RIGHT_SHOULDER, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_SHOULDER);
		UpdateButton(XboxButtonID::GAMEPAD_A, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_A);
		UpdateButton(XboxButtonID::GAMEPAD_B, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_B);
		UpdateButton(XboxButtonID::GAMEPAD_X, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_X);
		UpdateButton(XboxButtonID::GAMEPAD_Y, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_Y);
	}
	else 
	{
		if (m_isConnected)
		{
			Reset();
		}
	}
}

//-----------------------------------------------------------------------------------------------------
void XboxController::Reset() {
	m_isConnected = false;
	m_leftTrigger = 0.f;
	m_rightTrigger = 0.f;
	for (int i = 0; i < XboxButtonID::NUM; i++) {
		m_buttons[i].m_wasPressedLastFrame = false;
		m_buttons[i].m_isPressed = false;
	}
	m_leftStick.Reset();
	m_rightStick.Reset();

	XINPUT_VIBRATION vibration = {};
	vibration.wLeftMotorSpeed = 0;
	vibration.wRightMotorSpeed = 0;
	XInputSetState(m_id, &vibration);
}

//-----------------------------------------------------------------------------------------------------
void XboxController::UpdateJoyStick(AnalogJoystick& out_joystick, short rawX, short rawY) {
	out_joystick.UpdatePosition(rawX > 0 ? (float)rawX/32767.f : (float)rawX/32768.f,
								rawY > 0 ? (float)rawY / 32767.f : (float)rawY / 32768.f);
}

//-----------------------------------------------------------------------------------------------------
void XboxController::UpdateTrigger(float& out_triggerValue, unsigned char rawValue) {
	out_triggerValue = rawValue;
}

//-----------------------------------------------------------------------------------------------------
void XboxController::UpdateButton(XboxButtonID buttonID, unsigned short buttonFlags, unsigned int buttonFlag) {
	m_buttons[buttonID].m_isPressed = (buttonFlags & buttonFlag) == buttonFlag;
}
