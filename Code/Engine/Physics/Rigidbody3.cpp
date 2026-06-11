#include "Engine/Physics/Rigidbody3.hpp"

//-----------------------------------------------------------------------------------------------
Rigidbody3::Rigidbody3(Transform* transform, float mass, bool useGravity) :
	m_transform(transform),
	m_mass(mass),
	m_useGravity(useGravity)
{
	m_position = m_transform->m_position;
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::AddForce(Vec3 const& force, bool isImpact) {
	if (isImpact) {
		m_velocity += force / m_mass;
	}
	else {
		m_netForce += force;
	}
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::Teleport(Vec3 const& newPosition, bool keepMomentum) {
	m_position = newPosition;
	if (!keepMomentum) {
		m_velocity = Vec3(0.f, 0.f, 0.f);
	}
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::SetVelocity(Vec3 const& newVelocity) {
	m_velocity = newVelocity;
}