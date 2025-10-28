#include "Engine/Math/LineSegment2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
LineSegment2::LineSegment2(LineSegment2 const& copyFrom) :
	m_start(copyFrom.m_start),
	m_end(copyFrom.m_end){
}

//-----------------------------------------------------------------------------------------------
LineSegment2::LineSegment2(float startX, float startY, float endX, float endY) :
	m_start(Vec2(startX, startY)),
	m_end(Vec2(endX, endY)){
}

//-----------------------------------------------------------------------------------------------
LineSegment2::LineSegment2(Vec2 const& start, Vec2 const& end) :
	m_start(start),
	m_end(end){
}

//-----------------------------------------------------------------------------------------------
void LineSegment2::Translate(Vec2 translation) {
	m_start += translation;
	m_end += translation;
}

//-----------------------------------------------------------------------------------------------
void LineSegment2::SetCenter(Vec2 newCenter) {
	Vec2 curCenter = (m_start + m_end) * 0.5f;
	Translate(newCenter - curCenter);
}

//-----------------------------------------------------------------------------------------------
void LineSegment2::RotateAboutCenter(float rotationDeltaDegrees) {
	Vec2 center = (m_start + m_end) * 0.5f;
	Vec2 centerToEnd = m_end - center;
	float length = centerToEnd.GetLength();
	float targetOrientation = centerToEnd.GetOrientationDegrees() + rotationDeltaDegrees;
	Vec2 newCenterToEnd = Vec2::MakeFromPolarDegrees(targetOrientation, length);
	m_end = center + newCenterToEnd;
	m_start = center - newCenterToEnd;
}