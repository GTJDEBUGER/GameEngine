#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/EulerAngles.hpp"

//-----------------------------------------------------------------------------------------------
struct Vec3
{
public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;

public:
	// Construction/Destruction
	~Vec3() {}												// destructor (do nothing)
	Vec3() {}												// default constructor (do nothing)
	Vec3(Vec3 const& copyFrom);							    // copy constructor (from another vec3)
	explicit Vec3(float initialX, float initialY, float initialZ);	// explicit constructor (from x, y, z)
	
	// Static methods
	static Vec3 const MakeFromPolarDegrees(float pitchDegrees, float yawDegrees, float length = 1.f);
	static Vec3 const MakeFromPolarRadians(float pitchRadians, float yawRadians, float length=1.f);

	// Accessors (const)
	float		GetLength() const;
	float       GetLengthXY() const;
	float		GetLengthSquared() const;
	float       GetLengthXYSquared() const;
	float       GetOrientationAboutZDegrees() const;
	float       GetOrientationAboutZRadians() const;
	float       GetOrientationAboutYDegrees() const;
	float       GetOrientationAboutYRadians() const;
	EulerAngles GetOrientationDegrees() const;
	Vec3 const	GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const;
	Vec3 const	GetRotatedAboutZRadians(float rotationRadiansAboutZ) const;
	Vec3 const  GetRotatedAboutAxisDegrees(Vec3 const& rotationAxis, float rotationDegrees) const;
	Vec3 const	GetClampedToMaxLength(float maxLength) const;
	Vec3 const	GetNormalized() const;
	Vec2 const	GetXY() const;
	Vec3 const  GetePerpendicular3D() const;

	// Mutators
	void        SetFromText(char const* text);

	// Operators (const)
	bool		operator==(Vec3 const& compare) const;			// vec3 == vec3
	bool		operator!=(Vec3 const& compare) const;			// vec3 != vec3
	Vec3 const	operator+(Vec3 const& vecToAdd) const;			// vec3 + vec3
	Vec3 const	operator-(Vec3 const& vecToSubtract) const;		// vec3 - vec3
	Vec3 const	operator-() const;								// -vec3, i.e. "unary negation"
	Vec3 const	operator*(float uniformScale) const;			// vec3 * float
	Vec3 const	operator*(Vec3 const& vecToMultiply) const;		// vec3 * vec3
	Vec3 const	operator/(float inverseScale) const;			// vec3 / float

	// Operators (self-mutating / non-const)
	void		operator+=(Vec3 const& vecToAdd);				// vec3 += vec3
	void		operator-=(Vec3 const& vecToSubtract);			// vec3 -= vec3
	void		operator*=(const float uniformScale);			// vec3 *= float
	void		operator/=(const float uniformDivisor);			// vec3 /= float
	void		operator=(Vec3 const& copyFrom);				// vec3 = vec3

	// Standalone "friend" functions that are conceptually, but not actually, part of Vec3::
	friend Vec3 const operator*(float uniformScale, Vec3 const& vecToScale);	// float * vec3// explicit constructor (from x, y, z)
};