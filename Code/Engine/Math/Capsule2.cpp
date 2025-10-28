#include "Engine/Math/Capsule2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
Capsule2::Capsule2(Capsule2 const& copyFrom) :
	m_start(copyFrom.m_start),
	m_end(copyFrom.m_end),
	m_radius(copyFrom.m_radius){
}

//-----------------------------------------------------------------------------------------------
Capsule2::Capsule2(float startX, float startY, float endX, float endY, float radius) :
	m_start(Vec2(startX, startY)),
	m_end(Vec2(endX, endY)),
	m_radius(radius){
}

//-----------------------------------------------------------------------------------------------
Capsule2::Capsule2(Vec2 const& start, Vec2 const& end, float radius) :
	m_start(start),
	m_end(end),
	m_radius(radius){
}

//-----------------------------------------------------------------------------------------------
void Capsule2::Translate(Vec2 translation) {
	m_start += translation;
	m_end += translation;
}

//-----------------------------------------------------------------------------------------------
void Capsule2::SetCenter(Vec2 newCenter) {
	Vec2 curCenter = (m_start + m_end) * 0.5f;
	Translate(newCenter - curCenter);
}

//-----------------------------------------------------------------------------------------------
void Capsule2::RotateAboutCenter(float rotationDeltaDegrees) {
	Vec2 center = (m_start + m_end) * 0.5f;
	Vec2 centerToEnd = m_end - center;
	float length = centerToEnd.GetLength();
	float targetOrientation = centerToEnd.GetOrientationDegrees() + rotationDeltaDegrees;
	Vec2 newCenterToEnd = Vec2::MakeFromPolarDegrees(targetOrientation, length);
	m_end = center + newCenterToEnd;
	m_start = center - newCenterToEnd;
}