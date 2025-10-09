#include <cstdlib>

#include "Engine/Math/RandomNumberGenerator.hpp"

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

