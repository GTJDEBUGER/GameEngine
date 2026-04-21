#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Math/AABB2.hpp"
#include <cstdlib>

//-----------------------------------------------------------------------------------------------
int RandomNumberGenerator::RollRandomIntLessThan(int maxNotInclusive) const
{
	return rand() % maxNotInclusive;
}

//-----------------------------------------------------------------------------------------------
int RandomNumberGenerator::RollRandomIntInRange(int minInclusive, int maxInclusive) const
{
	int range = maxInclusive - minInclusive + 1;
	return (rand() % range) + minInclusive;
}

//-----------------------------------------------------------------------------------------------
float RandomNumberGenerator::RollRandomFloatZeroToOne() const
{
	return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

//-----------------------------------------------------------------------------------------------
float RandomNumberGenerator::RollRandomFloatInRange(float minInclusive, float maxInclusive) const
{
	float range = maxInclusive - minInclusive;
	return (RollRandomFloatZeroToOne() * range) + minInclusive;
}

//-----------------------------------------------------------------------------------------------
Vec2 RandomNumberGenerator::RollRandomPosInAABB2(AABB2 const& bounds, float deadZone) const
{
	float x = RollRandomFloatInRange(bounds.m_mins.x + deadZone, bounds.m_maxs.x - deadZone);
	float y = RollRandomFloatInRange(bounds.m_mins.y + deadZone, bounds.m_maxs.y - deadZone);
	return Vec2(x, y);
}

