#pragma once
#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
struct Plane3
{
public:
	Vec3 m_normal;
	float m_distance;

public:
	~Plane3() {};
	Plane3() {};
	Plane3(Plane3 const& copyFrom);
	explicit Plane3(Vec3 const& normal, float distance);
	explicit Plane3(Vec3 const& pointA, Vec3 const& pointB, Vec3 const& pointC);
	float GetDistanceToPoint(Vec3 const& point) const;
};