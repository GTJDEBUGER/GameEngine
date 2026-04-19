#include "Engine/Math/FloatRange.hpp"
#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
FloatRange::FloatRange(FloatRange const& copyFrom)
	: m_min(copyFrom.m_min)
	, m_max(copyFrom.m_max) {
}

//-----------------------------------------------------------------------------------------------
FloatRange::FloatRange(float initialMin, float initialMax)
	: m_min(initialMin)
	, m_max(initialMax) {
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::IsOnRange(float inputVal) {
	return inputVal > m_min && inputVal < m_max;
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::IsOverlappingWith(FloatRange otherRange) {
	return !(otherRange.m_min > m_max || otherRange.m_max < m_min);
}

//-----------------------------------------------------------------------------------------------
float FloatRange::GetClampedFraction(float value) {
	if (value < m_min) return 0;
	if (value > m_max) return 1;
	return (value - m_min) / (m_max - m_min);
}

//-----------------------------------------------------------------------------------------------
float FloatRange::GetLength() const {
	return m_max - m_min;
}

//-----------------------------------------------------------------------------------------------
void FloatRange::SetFromText(char const* text){
	Strings splitedStrings = SplitStringOnDelimiter(text, '~');
	if (splitedStrings.size() == 2) {
		m_min = static_cast<float>(std::atof(splitedStrings[0].data()));
		m_max = static_cast<float>(std::atof(splitedStrings[1].data()));
	}
}

//-----------------------------------------------------------------------------------------------
void FloatRange::operator = (FloatRange const& copyFrom)
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::operator == (FloatRange const& compare) const
{
	return (m_min == compare.m_min) && (m_max == compare.m_max);
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::operator != (FloatRange const& compare) const
{
	return (m_min != compare.m_min) || (m_max != compare.m_max);
}

//-----------------------------------------------------------------------------------------------
const FloatRange FloatRange::ZERO = FloatRange(0.f,0.f);
const FloatRange FloatRange::ONE = FloatRange(1.f, 1.f);
const FloatRange FloatRange::ZERO_TO_ONE = FloatRange(0.f, 1.f);