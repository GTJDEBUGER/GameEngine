#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
Plane3::Plane3(Plane3 const& copyFrom) :
	m_normal(copyFrom.m_normal),
	m_distance(copyFrom.m_distance) {
}

//-----------------------------------------------------------------------------------------------
Plane3::Plane3(Vec3 const& normal, float distance) :
	m_normal(normal),
	m_distance(distance) {
}

//-----------------------------------------------------------------------------------------------
Plane3::Plane3(Vec3 const& pointA, Vec3 const& pointB, Vec3 const& pointC) {
	Vec3 vectorAB = pointB - pointA;
	Vec3 vectorAC = pointC - pointA;

	m_normal = CrossProduct3D(vectorAB, vectorAC).GetNormalized();

	m_distance = DotProduct3D(m_normal, pointA);
}

//-----------------------------------------------------------------------------------------------
float Plane3::GetDistanceToPoint(Vec3 const& point) const {
	return DotProduct3D(m_normal, point) - m_distance;
}