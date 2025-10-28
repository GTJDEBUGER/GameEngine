#include "IntRange.hpp"

//-----------------------------------------------------------------------------------------------
IntRange::IntRange(IntRange const& copyFrom)
	: m_min(copyFrom.m_min)
	, m_max(copyFrom.m_max) {
}

//-----------------------------------------------------------------------------------------------
IntRange::IntRange(int initialMin, int initialMax)
	: m_min(initialMin)
	, m_max(initialMax) {
}

//-----------------------------------------------------------------------------------------------
bool IntRange::IsOnRange(int inputVal) {
	return inputVal > m_min && inputVal < m_max;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::IsOverlappingWith(IntRange otherRange) {
	return !(otherRange.m_min > m_max || otherRange.m_max < m_min);
}

//-----------------------------------------------------------------------------------------------
void IntRange::operator = (IntRange const& copyFrom)
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::operator == (IntRange const& compare) const
{
	return (m_min == compare.m_min) && (m_max == compare.m_max);
}

//-----------------------------------------------------------------------------------------------
bool IntRange::operator != (IntRange const& compare) const
{
	return (m_min != compare.m_min) || (m_max != compare.m_max);
}

//-----------------------------------------------------------------------------------------------
const IntRange IntRange::ZERO = IntRange(0, 0);
const IntRange IntRange::ONE = IntRange(1, 1);
const IntRange IntRange::ZERO_TO_ONE = IntRange(0, 1);