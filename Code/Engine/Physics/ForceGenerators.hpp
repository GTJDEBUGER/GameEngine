#pragma once
#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
class Rigidbody3;

//-----------------------------------------------------------------------------------------------
class ForceGenerator
{
public:
	virtual ~ForceGenerator() = default;

	virtual void UpdateForce(Rigidbody3* body, float deltaSeconds) = 0;
};

//-----------------------------------------------------------------------------------------------
class GravityGenerator : public ForceGenerator
{
public:
	Vec3 m_gravity;

public:
	GravityGenerator(Vec3 const& gravity);
	virtual ~GravityGenerator() = default;

	virtual void UpdateForce(Rigidbody3* body, float deltaSeconds) override;
};