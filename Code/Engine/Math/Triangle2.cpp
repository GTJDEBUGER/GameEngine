#include "Engine/Math/Triangle2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
Triangle2::Triangle2(Triangle2 const& copyFrom){
	m_pointsCounterClockwise[0] = copyFrom.m_pointsCounterClockwise[0];
	m_pointsCounterClockwise[1] = copyFrom.m_pointsCounterClockwise[1];
	m_pointsCounterClockwise[2] = copyFrom.m_pointsCounterClockwise[2];
}

//-----------------------------------------------------------------------------------------------
Triangle2::Triangle2(Vec2 const& point1, Vec2 const& point2, Vec2 const& point3){
	m_pointsCounterClockwise[0] = point1;
	m_pointsCounterClockwise[1] = point2;
	m_pointsCounterClockwise[2] = point3;
}

//-----------------------------------------------------------------------------------------------
void Triangle2::Translate(Vec2 translation) {
	m_pointsCounterClockwise[0] += translation;
	m_pointsCounterClockwise[1] += translation;
	m_pointsCounterClockwise[2] += translation;
}