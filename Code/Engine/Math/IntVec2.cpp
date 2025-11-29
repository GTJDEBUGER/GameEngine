#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/StringUtils.hpp"
#include <math.h>

//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2(const IntVec2& copyFrom)
	: x(copyFrom.x)
	, y(copyFrom.y) {
}

//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2(int initialX, int initialY) 
	: x(initialX)
	, y(initialY){
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetLength() const {
	return sqrtf(static_cast<float>(x*x + y*y));
}

//-----------------------------------------------------------------------------------------------
int IntVec2::GetTaxicabLength() const {
	return abs(x) + abs(y);
}

//-----------------------------------------------------------------------------------------------
int IntVec2::GetLengthSquared() const {
	return x * x + y * y;
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetOrientationRadians() const {
	return atan2f(static_cast<float>(y), static_cast<float>(x));
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetOrientationDegrees() const {
	return Atan2Degrees(static_cast<float>(y), static_cast<float>(x));
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::GetRotatedBy90Degrees() const {
	return IntVec2(-y, x);
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::GetRotatedByMinus90Degrees() const {
	return IntVec2(y, -x);
}

//-----------------------------------------------------------------------------------------------
Vec2 const IntVec2::GetVec2() const {
	return Vec2(static_cast<float>(x), static_cast<float>(y));
}

//-----------------------------------------------------------------------------------------------
void IntVec2::Rotate90Degrees() {
	int temp = x;
	x = -y;
	y = temp;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::RotateMinus90Degrees() {
	int temp = x;
	x = y;
	y = -temp;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::SetFromText(char const* text) {
	Strings splitedStrings = SplitStringOnDelimiter(text, ',');
	if (splitedStrings.size() == 2) {
		x = std::atoi(splitedStrings[0].data());
		y = std::atoi(splitedStrings[1].data());
	}
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator + (IntVec2 const& vecToAdd) const
{
	return IntVec2(x + vecToAdd.x, y + vecToAdd.y);
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator-(IntVec2 const& vecToSubtract) const
{
	return IntVec2(x - vecToSubtract.x, y - vecToSubtract.y);
}

//------------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator-() const
{
	return IntVec2(-x, -y);
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator+=(IntVec2 const& vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator-=(IntVec2 const& vecToSubtract)
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator=(IntVec2 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator==(IntVec2 const& compare) const
{
	return (x == compare.x) && (y == compare.y);
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator!=(IntVec2 const& compare) const
{
	return (x != compare.x) || (y != compare.y);
}