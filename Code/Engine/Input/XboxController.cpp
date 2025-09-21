#define WIN32_LEAN_AND_MEAN		
#include <windows.h>
#include <Xinput.h>
#pragma comment(lib, "xinput")

#include "Engine/Input/XboxController.hpp"

//-----------------------------------------------------------------------------------------------------
XboxController::XboxController() {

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
	return m_buttons[buttonID.ID];
}

//-----------------------------------------------------------------------------------------------------
bool XboxController::IsButtonDown(XboxButtonID buttonID) const {
	return m_buttons[buttonID.ID].m_isPressed && m_buttons[buttonID.ID].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool XboxController::WasButtonJustPressed(XboxButtonID buttonID) const {
	return m_buttons[buttonID.ID].m_isPressed && !m_buttons[buttonID.ID].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
bool XboxController::WasButtonJustReleased(XboxButtonID buttonID) const {
	return !m_buttons[buttonID.ID].m_isPressed && m_buttons[buttonID.ID].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------------
void XboxController::Update() {

}

//-----------------------------------------------------------------------------------------------------
void XboxController::Reset() {

}

//-----------------------------------------------------------------------------------------------------
void XboxController::UpdateJoyStick(AnalogJoystick& out_joystick, short rawX, short rawY) {
	out_joystick.UpdatePosition(rawX, rawY);
}

//-----------------------------------------------------------------------------------------------------
void XboxController::UpdateTrigger(float& out_triggerValue, unsigned char rawValue) {
	out_triggerValue = rawValue;
}

//-----------------------------------------------------------------------------------------------------
void XboxController::UpdateButton(XboxButtonID buttonID, unsigned short buttonFlags, unsigned int buttonFlag) {
	
}
