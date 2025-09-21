#include "AnalogJoystick.hpp"

//-----------------------------------------------------------------------------------------------------
Vec2 AnalogJoystick::GetPosition() const{
	return m_correctedPosition;
}

//-----------------------------------------------------------------------------------------------------
float AnalogJoystick::GetMagnitude() const {
	return m_correctedPosition.GetLength();
}

//-----------------------------------------------------------------------------------------------------
float AnalogJoystick::GetOrientation() const {
	return m_correctedPosition.GetOrientationDegrees();
}

//-----------------------------------------------------------------------------------------------------
Vec2 AnalogJoystick::GetRawUncorrectedPosition() const {
	return m_rawPosition;
}

//-----------------------------------------------------------------------------------------------------
float AnalogJoystick::GetInnerDeadZoneFraction() const {
	return m_innerDeadZoneFraction;
}

//-----------------------------------------------------------------------------------------------------
float AnalogJoystick::GetOuterDeadZoneFraction() const {
	return m_outerDeadZoneFraction;
}

//-----------------------------------------------------------------------------------------------------
void AnalogJoystick::Reset() {

}

//-----------------------------------------------------------------------------------------------------
void AnalogJoystick::SetDeadZoneThresholds(float normalizedInnerDeadZoneThreshold, float normalizedOuterDeadZoneThreashold) {
	m_innerDeadZoneFraction = normalizedInnerDeadZoneThreshold;
	m_outerDeadZoneFraction = normalizedOuterDeadZoneThreashold;
}

//-----------------------------------------------------------------------------------------------------
void AnalogJoystick::UpdatePosition(float rawNormalizedX, float rawNormalizedY) {
	m_rawPosition = Vec2(rawNormalizedX, rawNormalizedY);
}