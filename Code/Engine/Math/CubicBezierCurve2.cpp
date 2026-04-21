#include "Engine/Math/CubicBezierCurve2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/CubicHermiteCurve2.hpp"

//-----------------------------------------------------------------------------------------------
CubicBezierCurve2::CubicBezierCurve2(Vec2 startPos, Vec2 guidPos1, Vec2 guidPos2, Vec2 endPos)
	: m_startPos(startPos)
	, m_guidPos1(guidPos1)
	, m_guidPos2(guidPos2)
	, m_endPos(endPos) {
}

//-----------------------------------------------------------------------------------------------
CubicBezierCurve2::CubicBezierCurve2(CubicHermiteCurve2 const& fromHermite) {
	m_startPos = fromHermite.m_startPos;
	m_endPos = fromHermite.m_endPos;
	m_guidPos1 = fromHermite.m_startPos + fromHermite.m_startVel / 3.f;
	m_guidPos2 = fromHermite.m_endPos - fromHermite.m_endVel / 3.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicBezierCurve2::EvaluateAtParametric(float paramatricZeroToOne) const {
	float t = GetClampedZeroToOne(paramatricZeroToOne);
	float oneMinusT = 1.f - t;
	return oneMinusT * oneMinusT * oneMinusT * m_startPos
		+ 3.f * oneMinusT * oneMinusT * t * m_guidPos1
		+ 3.f * oneMinusT * t * t * m_guidPos2
		+ t * t * t * m_endPos;
}

//-----------------------------------------------------------------------------------------------
float CubicBezierCurve2::GetApproximateLength(int numSubdivisions) const {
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
Vec2 CubicBezierCurve2::EvaluateAtApproximateDistance(float distanceAlongCurve, int numSubdivisions) const {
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