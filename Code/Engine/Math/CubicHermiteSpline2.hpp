#pragma once
#include "Engine/Math/Vec2.hpp"
#include <vector>

//----------------------------------------------------------------------------------------------
class CubicHermiteCurve2;

//-----------------------------------------------------------------------------------------------
class CubicHermiteSpline2 {
public:
	CubicHermiteSpline2(std::vector<Vec2> const& positions);
	CubicHermiteSpline2(std::vector<Vec2> const& positions, std::vector<Vec2> const& velocities);
	~CubicHermiteSpline2();

	Vec2 EvaluateAtParametric(float t) const;
	float GetApproximateLength(int numSubdivisions) const;
	Vec2 EvaluateAtApproximateDistance(float distance, int numSubdivisions) const;

public:
	std::vector<Vec2> m_positions;
	std::vector<Vec2> m_velocities;
	std::vector<CubicHermiteCurve2*> m_segments;
};