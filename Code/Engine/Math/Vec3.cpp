#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/Mat44.hpp"

#include <math.h>

//-----------------------------------------------------------------------------------------------
Vec3::Vec3(Vec3 const& copyFrom) // copy constructor (from another vec3)
	: x(copyFrom.x)
	, y(copyFrom.y)
	, z(copyFrom.z)
{
}

//-----------------------------------------------------------------------------------------------
Vec3::Vec3(float initialX, float initialY, float initialZ) // explicit constructor (from x, y, z)
	: x(initialX)
	, y(initialY)
	, z(initialZ)
{
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::MakeFromPolarDegrees(float pitchDegrees, float yawDegrees, float length) {
	float cosPitch = CosDegrees(pitchDegrees);
	float sinPitch = SinDegrees(pitchDegrees);
	float cosYaw = CosDegrees(yawDegrees);
	float sinYaw = SinDegrees(yawDegrees);

	return Vec3(
		length * cosPitch * cosYaw,
		length * cosPitch * sinYaw,
		length * sinPitch
	);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::MakeFromPolarRadians(float pitchRadians, float yawRadians, float length) {
	float cosPitch = cosf(pitchRadians);
	float sinPitch = sinf(pitchRadians);
	float cosYaw = cosf(yawRadians);
	float sinYaw = sinf(yawRadians);

	return Vec3(
		length * cosPitch * cosYaw,
		length * cosPitch * sinYaw,
		length * sinPitch
	);
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLength() const
{
	return sqrtf((x * x) + (y * y) + (z * z));
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthXY() const
{
	return sqrtf((x * x) + (y * y));
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthSquared() const
{
	return (x * x) + (y * y) + (z * z);
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthXYSquared() const
{
	return (x * x) + (y * y);
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutZDegrees() const
{
	return Atan2Degrees(y, x);
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutZRadians() const
{
	return atan2f(y, x);
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutYDegrees() const
{
	return Atan2Degrees(z, GetLengthXY());
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutYRadians() const
{
	return atan2f(z, GetLengthXY());
}

//-----------------------------------------------------------------------------------------------
EulerAngles Vec3::GetOrientationDegrees() const
{
	float pitch = Atan2Degrees(z, GetLengthXY());
	float yaw = Atan2Degrees(y, x);
	return EulerAngles(yaw, -pitch, 0.f);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const
{
	float cosTheta = CosDegrees(rotationDegreesAboutZ);
	float sinTheta = SinDegrees(rotationDegreesAboutZ);
	return Vec3((x * cosTheta) - (y * sinTheta), (x * sinTheta) + (y * cosTheta), z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutZRadians(float rotationRadiansAboutZ) const
{
	float cosTheta = cosf(rotationRadiansAboutZ);
	float sinTheta = sinf(rotationRadiansAboutZ);
	return Vec3((x * cosTheta) - (y * sinTheta), (x * sinTheta) + (y * cosTheta), z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutAxisDegrees(Vec3 const& rotationAxis, float rotationDegrees) const
{
	Mat44 rotationMatrix = Mat44::MakeRotationDegrees(rotationAxis, rotationDegrees);
	return rotationMatrix.TransformPosition3D(*this);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetClampedToMaxLength(float maxLength) const
{
	float lengthSquared = GetLengthSquared();
	if (lengthSquared > (maxLength * maxLength))
	{
		float length = sqrtf(lengthSquared);
		return Vec3((x / length) * maxLength, (y / length) * maxLength, (z / length) * maxLength);
	}
	return Vec3(x, y, z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetNormalized() const
{
	float length = GetLength();
	if (length > 0.f)
	{
		return Vec3(x / length, y / length, z / length);
	}
	return Vec3(0.f, 0.f, 0.f);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec3::GetXY() const
{
	return Vec2(x, y);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetePerpendicular3D() const
{
	Vec3 aidVec(0,0,1.f);
	return CrossProduct3D(aidVec, *this).GetNormalized();
}

//-----------------------------------------------------------------------------------------------
void Vec3::SetFromText(char const* text) {
	Strings splitedStrings = SplitStringOnDelimiter(text, ',');
	if (splitedStrings.size() == 3) {
		x = static_cast<float>(std::atof(splitedStrings[0].data()));
		y = static_cast<float>(std::atof(splitedStrings[1].data()));
		z = static_cast<float>(std::atof(splitedStrings[2].data()));
	}
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator+(Vec3 const& vecToAdd) const
{
	return Vec3(x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator-(Vec3 const& vecToSubtract) const
{
	return Vec3(x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z);
}

//------------------------------------------------------------------------------------------------
Vec3 const Vec3::operator-() const
{
	return Vec3(-x, -y, -z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator*(float uniformScale) const
{
	return Vec3(uniformScale * x, uniformScale * y, uniformScale * z);
}

//------------------------------------------------------------------------------------------------	
Vec3 const Vec3::operator*(Vec3 const& vecToMultiply) const
{
	return Vec3(x * vecToMultiply.x, y * vecToMultiply.y, z * vecToMultiply.z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator/(float inverseScale) const
{
	return Vec3(x / inverseScale, y / inverseScale, z / inverseScale);
}

//-----------------------------------------------------------------------------------------------
bool Vec3::operator==(Vec3 const& compare) const
{
	return (x == compare.x) && (y == compare.y) && (z == compare.z);
}

//-----------------------------------------------------------------------------------------------
bool Vec3::operator!=(Vec3 const& compare) const
{
	return (x != compare.x) || (y != compare.y) || (z != compare.z);
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator+=(Vec3 const& vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator-=(Vec3 const& vecToSubtract)
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator*=(const float uniformScale)
{
	x *= uniformScale;
	y *= uniformScale;
	z *= uniformScale;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator/=(const float uniformDivisor)
{
	x /= uniformDivisor;
	y /= uniformDivisor;
	z /= uniformDivisor;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator=(Vec3 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

//-----------------------------------------------------------------------------------------------
Vec3 const operator*(float uniformScale, Vec3 const& vecToScale)
{
	return Vec3(uniformScale * vecToScale.x, uniformScale * vecToScale.y, uniformScale * vecToScale.z);
}
