#pragma once
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
class CubicHermiteCurve2;

//-----------------------------------------------------------------------------------------------
class CubicBezierCurve2
{
public:
	CubicBezierCurve2(Vec2 startPos, Vec2 guidPos1, Vec2 guidPos2, Vec2 endPos);
	explicit CubicBezierCurve2(CubicHermiteCurve2 const& fromHermite);

	Vec2 EvaluateAtParametric(float paramatricZeroToOne) const;
	float GetApproximateLength(int numSubdivisions = 64) const;
	Vec2 EvaluateAtApproximateDistance(float distanceAlongCurve, int numSubdivisions = 64) const;

public:
	Vec2 m_startPos;
	Vec2 m_guidPos1;
	Vec2 m_guidPos2;
	Vec2 m_endPos;
};