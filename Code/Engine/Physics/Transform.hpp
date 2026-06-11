#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"

//-----------------------------------------------------------------------------------------------
class Transform
{
public:
	Transform(Vec3 const& position, EulerAngles const& orientation = EulerAngles(), Vec3 const& scale = Vec3(1.f, 1.f, 1.f));
	~Transform() = default;

public:
	Vec3 m_position;
	EulerAngles m_orientation;
	Vec3 m_scale = Vec3(1.f, 1.f, 1.f);
};