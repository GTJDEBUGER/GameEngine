#pragma once

//-----------------------------------------------------------------------------------------------
struct IntRange
{
public:
	int m_min = 0;
	int m_max = 0;

public:
	~IntRange() {}
	IntRange() {}
	IntRange(IntRange const& copyFrom);
	explicit IntRange(int initialMin, int initialMax);

	bool                    IsOnRange(int inputVal);
	bool                    IsOverlappingWith(IntRange otherRange);

	void		            operator=(IntRange const& copyFrom);
	bool		            operator==(IntRange const& compare) const;
	bool		            operator!=(IntRange const& compare) const;

	static const IntRange ZERO;
	static const IntRange ONE;
	static const IntRange ZERO_TO_ONE;
};