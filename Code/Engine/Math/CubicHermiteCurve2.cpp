#include "Engine/Math/CubicHermiteCurve2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/CubicBezierCurve2.hpp"

//-----------------------------------------------------------------------------------------------
CubicHermiteCurve2::CubicHermiteCurve2(Vec2 startPos, Vec2 startVel, Vec2 endPos, Vec2 endVel)
	: m_startPos(startPos)
	, m_startVel(startVel)
	, m_endPos(endPos)
	, m_endVel(endVel) {
}

//-----------------------------------------------------------------------------------------------
CubicHermiteCurve2::CubicHermiteCurve2(CubicBezierCurve2 const& copy) {
	m_startPos = copy.m_startPos;
	m_endPos = copy.m_endPos;
	m_startVel = (copy.m_guidPos1 - copy.m_startPos) * 3.f;
	m_endVel = (copy.m_endPos - copy.m_guidPos2) * 3.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2::EvaluateAtParametric(float paramatricZeroToOne) const {
	float t = GetClampedZeroToOne(paramatricZeroToOne);
	float t2 = t * t;
	float t3 = t2 * t;

	float h00 = 2.f * t3 - 3.f * t2 + 1.f;
	float h10 = t3 - 2.f * t2 + t;
	float h01 = -2.f * t3 + 3.f * t2;
	float h11 = t3 - t2;

	return (h00 * m_startPos) + (h10 * m_startVel) + (h01 * m_endPos) + (h11 * m_endVel);
}

//-----------------------------------------------------------------------------------------------
float CubicHermiteCurve2::GetApproximateLength(int numSubdivisions) const {
	float length = 0.f;
	Vec2 prevPoint = m_startPos;
	for (int i = 1; i <= numSubdivisions; i++) {
		float t = (float)i / (float)numSubdivisions;
		Vec2 curPoint = EvaluateAtParametric(t);
		length += (curPoint - prevPoint).GetLength();
		prevPoint = curPoint;
	}
	return length;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2::EvaluateAtApproximateDistance(float distanceAlongCurve, int numSubdivisions) const {
	float totalLength = GetApproximateLength(numSubdivisions);
	float clampedDistance = GetClamped(distanceAlongCurve, 0.f, totalLength);
	float accumulatedLength = 0.f;
	Vec2 prevPoint = m_startPos;
	for (int i = 1; i <= numSubdivisions; i++) {
		float t = (float)i / (float)numSubdivisions;
		Vec2 curPoint = EvaluateAtParametric(t);
		float segmentLength = (curPoint - prevPoint).GetLength();
		if (accumulatedLength + segmentLength >= clampedDistance) {
			float remainingDistance = clampedDistance - accumulatedLength;
			float segmentT = remainingDistance / segmentLength;
			return Interpolate(prevPoint, curPoint, segmentT);
		}
		accumulatedLength += segmentLength;
		prevPoint = curPoint;
	}
	return m_endPos;
}