#pragma once
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
struct Triangle2 {
public:
	Vec2  m_pointsCounterClockwise[3];

public:
	Triangle2() {};
	~Triangle2() {};
	Triangle2(Triangle2 const& copyFrom);
	explicit Triangle2(Vec2 const& point1, Vec2 const& point2, Vec2 const& point3);

	void Translate(Vec2 translation);
};