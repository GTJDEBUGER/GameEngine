#pragma once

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
};