#pragma once
#include "Engine/Physics/Transform.hpp"

//-----------------------------------------------------------------------------------------------
class Rigidbody3
{
	friend class PhysicsSystem; // Only the PhysicsSystem can create/destroy Rigidbody3 objects!

private:
	Rigidbody3(Transform* transform, float mass = 1.f, bool useGravity = true);
	~Rigidbody3() = default;

public:
	void AddForce(Vec3 const& force, bool isImpact=false);
	void Teleport(Vec3 const& newPosition, bool keepMomentum = true);
	void SetVelocity(Vec3 const& newVelocity);

public:
	Transform* m_transform;
	float      m_mass = 1.f;
	bool       m_useGravity = true;

	Vec3       m_position = Vec3(0.f, 0.f, 0.f);
	Vec3       m_netForce = Vec3(0.f, 0.f, 0.f);
	Vec3       m_acceleration = Vec3(0.f, 0.f, 0.f);
	Vec3       m_velocity = Vec3(0.f, 0.f, 0.f);
};