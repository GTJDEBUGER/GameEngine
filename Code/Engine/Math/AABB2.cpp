#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
AABB2::AABB2(AABB2 const& copyFrom)
	: m_mins(copyFrom.m_mins)
	, m_maxs(copyFrom.m_maxs) {
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2(float minX, float minY, float maxX, float maxY) 
	: m_mins(Vec2(minX,minY))
	, m_maxs(Vec2(maxX,maxY)){
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2(Vec2 const& mins, Vec2 const& maxs) 
	: m_mins(mins)
	, m_maxs(maxs){
}

//-----------------------------------------------------------------------------------------------
bool AABB2::IsPointInside(Vec2 const& point) const {
	return point.x < m_maxs.x && point.x > m_mins.x &&
		point.y < m_maxs.y && point.y > m_mins.y;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetCenter() const{
	return (m_mins + m_maxs) / 2.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetDimensions() const {
	return m_maxs - m_mins;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetNearestPoint(Vec2 const& referencePosition) const {
	return Vec2(GetClamped(referencePosition.x,m_mins.x,m_maxs.x), 
				GetClamped(referencePosition.y, m_mins.y, m_maxs.y));
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetPointAtUV(Vec2 const& uv) const {
	return Vec2(Interpolate(m_mins.x, m_maxs.x, uv.x),
				Interpolate(m_mins.y, m_maxs.y, uv.y));
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetUVForPoint(Vec2 const& point) const {
	return Vec2(GetFractionWithinRange(point.x, m_mins.x, m_maxs.x),
				GetFractionWithinRange(point.y, m_mins.y, m_maxs.y));
}

//-----------------------------------------------------------------------------------------------
void AABB2::Translate(Vec2 const& translationToApply) {
	m_mins += translationToApply;
	m_maxs += translationToApply;
}

//-----------------------------------------------------------------------------------------------
void AABB2::SetCenter(Vec2 const& newCenter) {
	Vec2 translationToApply = newCenter - GetCenter();
	Translate(translationToApply);
}

//-----------------------------------------------------------------------------------------------
void AABB2::SetDimensions(Vec2 const& newDimensions) {
	Vec2 centerPoint = GetCenter();
	m_mins = centerPoint - newDimensions / 2.f;
	m_maxs = centerPoint + newDimensions / 2.f;
}

//-----------------------------------------------------------------------------------------------
void AABB2::StretchToIncludePoint(Vec2 const& point) {
	Vec2 nearestPoint = GetNearestPoint(point);
	if (nearestPoint == point) {
		return;
	}

	if (point.x < m_mins.x) {
		m_mins.x = point.x;
	}
	else if(point.x > m_maxs.x){
		m_maxs.x = point.x;
	}

	if (point.y < m_mins.y) {
		m_mins.y = point.y;
	}
	else if(point.y > m_maxs.y){
		m_maxs.y = point.y;
	}
}

//-----------------------------------------------------------------------------------------------
bool AABB2::operator==(AABB2 const& compare) const {
	return m_mins == compare.m_mins && m_maxs == compare.m_maxs;
}

//-----------------------------------------------------------------------------------------------
bool AABB2::operator!=(AABB2 const& compare) const {
	return !operator==(compare);
}

//-----------------------------------------------------------------------------------------------
AABB2 AABB2::CreatePaneInBound(AABB2 const& bound, float leftPercent, float rightPercent, float topPercent, float bottomPercent) {
	float width = bound.m_maxs.x - bound.m_mins.x;
	float height = bound.m_maxs.y - bound.m_mins.y;

	float toLeft = width * leftPercent;
	float toRight = width * rightPercent;
	float toTop = height * topPercent;
	float toBottom = height * bottomPercent;

	Vec2 newMins(bound.m_mins.x + toLeft, bound.m_mins.y + toBottom);
	Vec2 newMaxs(bound.m_maxs.x - toRight, bound.m_maxs.y - toTop);

	return AABB2(newMins, newMaxs);
}

//-----------------------------------------------------------------------------------------------
AABB2 const AABB2::ZERO_TO_ONE = AABB2(0,0,1,1);