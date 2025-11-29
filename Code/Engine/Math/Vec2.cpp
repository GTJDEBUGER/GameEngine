#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/IntVec2.hpp"

#include <math.h>

//-----------------------------------------------------------------------------------------------
Vec2::Vec2( Vec2 const& copy )
	: x( copy.x )
	, y( copy.y )
{
}


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( float initialX, float initialY )
	: x( initialX )
	, y( initialY )
{
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromPolarDegrees(float orientationDegrees, float length)
{
	return Vec2( length * CosDegrees( orientationDegrees ), length * SinDegrees( orientationDegrees ) );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromPolarRadians(float orientationRadians, float length)
{
	return Vec2( length * cosf( orientationRadians ), length * sinf( orientationRadians ) );
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetLength() const
{
	return sqrtf( (x * x) + (y * y) );
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetLengthSquared() const
{
	return (x * x) + (y * y);
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetOrientationDegrees() const
{
	return Atan2Degrees( y, x );
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetOrientationRadians() const
{
	return atan2f( y, x );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedBy90Degrees() const
{
	return Vec2( -y, x );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByMinus90Degrees() const
{
	return Vec2( y, -x );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByDegrees(float rotationDegrees) const
{
	float cosTheta = CosDegrees( rotationDegrees );
	float sinTheta = SinDegrees( rotationDegrees );
	return Vec2( (cosTheta * x) - (sinTheta * y), (sinTheta * x) + (cosTheta * y) );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByRadians(float rotationRadians) const
{
	float cosTheta = cosf( rotationRadians );
	float sinTheta = sinf( rotationRadians );
	return Vec2( (cosTheta * x) - (sinTheta * y), (sinTheta * x) + (cosTheta * y) );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetClamped(float maxLength) const
{
	float lengthSquared = GetLengthSquared();
	if( lengthSquared > (maxLength * maxLength) )
	{
		float length = sqrtf( lengthSquared );
		return Vec2( (x / length) * maxLength, (y / length) * maxLength );
	}
	return Vec2( x, y );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetNormalized() const
{
	float length = GetLength();
	if( length > 0.f )
	{
		return Vec2( x / length, y / length );
	}
	return Vec2( 0.f, 0.f );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec2::GetVec3(float z) const
{
	return Vec3(x, y, z);
}

//-----------------------------------------------------------------------------------------------
IntVec2 const Vec2::GetIntVec2() const 
{
	return IntVec2(RoundDownToInt(x), RoundDownToInt(y));
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetOrientationDegrees(float orientationDegrees)
{
	float length = GetLength();
	x = length * CosDegrees( orientationDegrees );
	y = length * SinDegrees( orientationDegrees );
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetOrientationRadians(float orientationRadians)
{
	float length = GetLength();
	x = length * cosf( orientationRadians );
	y = length * sinf( orientationRadians );
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetPolarDegrees(float newOrientationDegrees, float newLength)
{
	x = newLength * CosDegrees( newOrientationDegrees );
	y = newLength * SinDegrees( newOrientationDegrees );
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetPolarRadians(float newOrientationRadians, float newLength)
{
	x = newLength * cosf( newOrientationRadians );
	y = newLength * sinf( newOrientationRadians );
}

//-----------------------------------------------------------------------------------------------
void Vec2::Rotate90Degrees()
{
	float oldX = x;
	x = -y;
	y = oldX;
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateMinus90Degrees()
{
	float oldX = x;
	x = y;
	y = -oldX;
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateDegrees(float rotationDegrees)
{
	float cosTheta = CosDegrees( rotationDegrees );
	float sinTheta = SinDegrees( rotationDegrees );
	float oldX = x;
	x = (cosTheta * oldX) - (sinTheta * y);
	y = (sinTheta * oldX) + (cosTheta * y);
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateRadians(float rotationRadians)
{
	float cosTheta = cosf( rotationRadians );
	float sinTheta = sinf( rotationRadians );
	float oldX = x;
	x = (cosTheta * oldX) - (sinTheta * y);
	y = (sinTheta * oldX) + (cosTheta * y);
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetLength(float newLength)
{
	float length = GetLength();
	if( length > 0.f )
	{
		x = (x / length) * newLength;
		y = (y / length) * newLength;
	}
	else
	{
		x = newLength;
		y = 0.f;
	}
}

//-----------------------------------------------------------------------------------------------
void Vec2::ClampLength(float maxLength)
{
	float lengthSquared = GetLengthSquared();
	if( lengthSquared > (maxLength * maxLength) )
	{
		float length = sqrtf( lengthSquared );
		x = (x / length) * maxLength;
		y = (y / length) * maxLength;
	}
}

//-----------------------------------------------------------------------------------------------
void Vec2::Normalize()
{
	float length = GetLength();
	if( length > 0.f )
	{
		x /= length;
		y /= length;
	}
	else
	{
		x = 0.f;
		y = 0.f;
	}
}

//-----------------------------------------------------------------------------------------------
float Vec2::NormalizeAndGetPreviousLength()
{
	float length = GetLength();
	if( length > 0.f )
	{
		x /= length;
		y /= length;
	}
	else
	{
		x = 0.f;
		y = 0.f;
	}
	return length;
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetFromText(char const* text) {
	Strings splitedStrings = SplitStringOnDelimiter(text, ',');
	if (splitedStrings.size() == 2) {
		x = static_cast<float>(std::atof(splitedStrings[0].data()));
		y = static_cast<float>(std::atof(splitedStrings[1].data()));
	}
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator + ( Vec2 const& vecToAdd ) const
{
	return Vec2( x + vecToAdd.x, y + vecToAdd.y );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-( Vec2 const& vecToSubtract ) const
{
	return Vec2( x - vecToSubtract.x, y - vecToSubtract.y );
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-() const
{
	return Vec2( -x, -y );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*( float uniformScale ) const
{
	return Vec2( uniformScale * x, uniformScale * y );
}


//------------------------------------------------------------------------------------------------?
Vec2 const Vec2::operator*( Vec2 const& vecToMultiply ) const
{
	return Vec2( x * vecToMultiply.x, y * vecToMultiply.y );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator/( float inverseScale ) const
{
	return Vec2( x / inverseScale, y / inverseScale );
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator+=( Vec2 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator-=( Vec2 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator/=( const float uniformDivisor )
{
	x /= uniformDivisor;
	y /= uniformDivisor;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator=( Vec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}


//-----------------------------------------------------------------------------------------------
Vec2 const operator*( float uniformScale, Vec2 const& vecToScale )
{
	return Vec2( uniformScale*vecToScale.x, uniformScale*vecToScale.y);
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator==( Vec2 const& compare ) const
{
	return (x==compare.x) && (y==compare.y);
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator!=( Vec2 const& compare ) const
{
	return (x != compare.x) || (y != compare.y);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetReflected(Vec2 const& normalOfSurfaceToReflectOffOf) const {
	Vec2 thisVec = Vec2(x,y);
	return thisVec - 2.f * DotProduct2D(normalOfSurfaceToReflectOffOf, thisVec)*normalOfSurfaceToReflectOffOf;
}

//-----------------------------------------------------------------------------------------------
void Vec2::Reflect(Vec2 const& normalOfSurfaceToReflectOffOf) {
	Vec2 thisVec = Vec2(x, y);
	thisVec = thisVec.GetReflected(normalOfSurfaceToReflectOffOf);
	x = thisVec.x;
	y = thisVec.y;
}
