#pragma once
#include "Engine/Math/Vec2.hpp"

//------------------------------------------------------------------------------
struct AABB2;

//------------------------------------------------------------------------------
class RandomNumberGenerator
{
public:
	~RandomNumberGenerator() = default;
	RandomNumberGenerator() = default;

public:
	int RollRandomIntLessThan(int maxNotInclusive) const;
	int RollRandomIntInRange(int minInclusive, int maxInclusive) const;
	float RollRandomFloatZeroToOne() const;
	float RollRandomFloatInRange(float minInclusive, float maxInclusive) const;
	Vec2 RollRandomPosInAABB2(AABB2 const& bounds, float deadZone = 0.f) const;
};