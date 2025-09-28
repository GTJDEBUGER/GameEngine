#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------------
Vec2 AnalogJoystick::GetPosition() const{
	return m_correctedPosition;
}

//-----------------------------------------------------------------------------------------------------
float AnalogJoystick::GetMagnitude() const {
	return m_correctedPosition.GetLength();
}

//-----------------------------------------------------------------------------------------------------
float AnalogJoystick::GetOrientationDegrees() const {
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
	m_rawPosition = Vec2(0.f, 0.f);
	m_correctedPosition = Vec2(0.f, 0.f);
}

//-----------------------------------------------------------------------------------------------------
void AnalogJoystick::SetDeadZoneThresholds(float normalizedInnerDeadZoneThreshold, float normalizedOuterDeadZoneThreashold) {
	m_innerDeadZoneFraction = normalizedInnerDeadZoneThreshold;
	m_outerDeadZoneFraction = normalizedOuterDeadZoneThreashold;
}

//-----------------------------------------------------------------------------------------------------
void AnalogJoystick::UpdatePosition(float rawNormalizedX, float rawNormalizedY) {
	m_rawPosition = Vec2(rawNormalizedX, rawNormalizedY);

	float length = m_rawPosition.GetLength();
	float orientation = m_rawPosition.GetOrientationDegrees();

	if (length < m_innerDeadZoneFraction) {
		length = 0.f;
	}
	else if (length >= m_innerDeadZoneFraction && length < m_outerDeadZoneFraction) {
		length = (length - m_innerDeadZoneFraction) / (m_outerDeadZoneFraction - m_innerDeadZoneFraction);
	}
	else {
		length = 1.f;
	}

	m_correctedPosition = Vec2::MakeFromPolarDegrees(orientation, length);
}