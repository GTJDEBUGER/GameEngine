#pragma once
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
struct LineSegment2 {
public:
	Vec2 m_start;
	Vec2 m_end;

public:
	LineSegment2() {};
	~LineSegment2() {};
	LineSegment2(LineSegment2 const& copyFrom);
	explicit LineSegment2(float startX, float startY, float endX, float endY);
	explicit LineSegment2(Vec2 const& start, Vec2 const& end);

	void Translate(Vec2 translation);
	void SetCenter(Vec2 newCenter);
	void RotateAboutCenter(float rotationDeltaDegrees);
};