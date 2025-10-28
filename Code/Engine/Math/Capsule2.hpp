#pragma once
#include "Engine/Math/Vec2.hpp"

struct LineSegment2;

//-----------------------------------------------------------------------------------------------
struct Capsule2 {
public:
	Vec2  m_start;
	Vec2  m_end;
	float m_radius;

public:
	Capsule2() {};
	~Capsule2() {};
	Capsule2(Capsule2 const& copyFrom);
	explicit Capsule2(float startX, float startY, float endX, float endY, float radius);
	explicit Capsule2(Vec2 const& start, Vec2 const& end, float radius);

	void Translate(Vec2 translation);
	void SetCenter(Vec2 newCenter);
	void RotateAboutCenter(float rotationDeltaDegrees);
};