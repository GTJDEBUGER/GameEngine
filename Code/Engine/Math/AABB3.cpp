#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
AABB3::AABB3(AABB3 const& copyFrom)
	: m_mins(copyFrom.m_mins)
	, m_maxs(copyFrom.m_maxs)
{
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3(float minX, float minY, float minZ, float maxX, float maxY, float maxZ)
	: m_mins(Vec3(minX, minY, minZ))
	, m_maxs(Vec3(maxX, maxY, maxZ))
{
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3(Vec3 const& mins, Vec3 const& maxs)
	: m_mins(mins)
	, m_maxs(maxs)
{
}

//-----------------------------------------------------------------------------------------------
bool AABB3::IsPointInside(Vec3 const& referencePosition) const {
	return (referencePosition.x <= m_maxs.x && referencePosition.x >= m_mins.x)
		&& (referencePosition.y <= m_maxs.y && referencePosition.y >= m_mins.y)
		&& (referencePosition.z <= m_maxs.z && referencePosition.z >= m_mins.z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const AABB3::GetNearestPoint(Vec3 const& referencePosition) const {
	return Vec3(
		GetClamped(referencePosition.x, m_mins.x, m_maxs.x),
		GetClamped(referencePosition.y, m_mins.y, m_maxs.y),
		GetClamped(referencePosition.z, m_mins.z, m_maxs.z)
	);
}

//-----------------------------------------------------------------------------------------------
Vec3 const AABB3::GetCenter() const {
	return (m_mins + m_maxs) * 0.5f;
}