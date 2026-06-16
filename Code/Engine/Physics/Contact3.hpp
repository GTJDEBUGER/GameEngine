#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat33.hpp"
#include "Engine/Physics/PhysicsMaterials.hpp"

//-----------------------------------------------------------------------------------------------
class Rigidbody3;

//-----------------------------------------------------------------------------------------------
struct Contact3
{
public:
	Rigidbody3* m_body[2] = { nullptr, nullptr };

	Vec3 m_contactPoint;
	Vec3 m_contactNormal;
	float m_penetration = 0.0f;

	PhysicsMaterial m_constactPhysicsMaterial;

	Mat33 m_contactToWorld;
	Vec3 m_contactVelocity;
	float m_desiredDeltaVelocity;

	Vec3 m_relativeContactPosition[2];

	void CalculateContactBasis();
	void CalculateInternals(float deltaSeconds);
};