#pragma once
#include "Engine/Math/EulerAngles.hpp"
//-----------------------------------------------------------------------------------------------
struct Vec3;

//-----------------------------------------------------------------------------------------------
struct Quaternion
{
public:
	float i = 0.f;
	float j = 0.f;
	float k = 0.f;
	float w = 1.f;

public:
	~Quaternion() {}
	Quaternion() {}
	Quaternion(Quaternion const& copyFrom);
	explicit Quaternion(float initialI, float initialJ, float initialK, float initialW);
	explicit Quaternion(EulerAngles const& eulerAnglesForm);
	explicit Quaternion(Vec3 const& axis, float orientation);

	float GetLength() const;
	Quaternion const GetNormalized() const;
	void Normalize();
	void AddScaledVector(Vec3 const& vectorToScaleAndAdd, float scale);
	EulerAngles GetAsEulerAngles() const;

	bool operator==(Quaternion const& compare) const;
	bool operator!=(Quaternion const& compare) const;
	void operator=(Quaternion const& copyFrom);
	Quaternion const operator*(Quaternion const& quaternionToMultiply) const;
	Quaternion const operator*(float uniformScale) const;
	Quaternion const operator/(float uniformScale) const;
	Quaternion const operator+(Quaternion const& quaternionToAdd) const;
	Quaternion const operator-(Quaternion const& quaternionToSubtract) const;
};