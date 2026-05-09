#include "Engine/Math/IntVec3.hpp"
#include "Engine/Core/StringUtils.hpp"
#include <math.h>

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3(const IntVec3& copyFrom)
	: x(copyFrom.x)
	, y(copyFrom.y)
	, z(copyFrom.z) {
}

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3(int initialX, int initialY, int initialZ)
	: x(initialX)
	, y(initialY)
	, z(initialZ) {
}

//-----------------------------------------------------------------------------------------------
float IntVec3::GetLength() const {
	return sqrtf(static_cast<float>(x*x + y*y + z*z));
}

//-----------------------------------------------------------------------------------------------
int IntVec3::GetTaxicabLength() const {
	return abs(x) + abs(y) + abs(z);
}

//-----------------------------------------------------------------------------------------------
int IntVec3::GetLengthSquared() const {
	return x * x + y * y + z * z;
}

//-----------------------------------------------------------------------------------------------
Vec3 const IntVec3::GetVec3() const {
	return Vec3(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
}

//-----------------------------------------------------------------------------------------------
void IntVec3::SetFromText(char const* text) {
	std::vector<std::string> tokens = SplitStringOnDelimiter(text, ',');
	if (tokens.size() == 3) {
		x = atoi(tokens[0].c_str());
		y = atoi(tokens[1].c_str());
		z = atoi(tokens[2].c_str());
	}
}

//-----------------------------------------------------------------------------------------------
IntVec3 const IntVec3::operator+(IntVec3 const& vecToAdd) const {
	return IntVec3(x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z);
}

//-----------------------------------------------------------------------------------------------
IntVec3 const IntVec3::operator-(IntVec3 const& vecToSubtract) const {
	return IntVec3(x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z);
}

//-----------------------------------------------------------------------------------------------
IntVec3 const IntVec3::operator-() const {
	return IntVec3(-x, -y, -z);
}

//-----------------------------------------------------------------------------------------------
void IntVec3::operator+=(IntVec3 const& vecToAdd) {
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
}

//-----------------------------------------------------------------------------------------------
void IntVec3::operator-=(IntVec3 const& vecToSubtract) {
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
}

//-----------------------------------------------------------------------------------------------
void IntVec3::operator=(const IntVec3& copyFrom) {
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

//-----------------------------------------------------------------------------------------------
bool IntVec3::operator==(IntVec3 const& compare) const {
	return (x == compare.x) && (y == compare.y) && (z == compare.z);
}

//-----------------------------------------------------------------------------------------------
bool IntVec3::operator!=(IntVec3 const& compare) const {
	return (x != compare.x) || (y != compare.y) || (z != compare.z);
}

