#include "Engine/Physics/ForceGenerators.hpp"
#include "Engine/Physics/Rigidbody3.hpp"

//-----------------------------------------------------------------------------------------------
GravityGenerator::GravityGenerator(Vec3 const& gravity) :
	m_gravity(gravity)
{
}

//-----------------------------------------------------------------------------------------------
void GravityGenerator::UpdateForce(Rigidbody3* body, [[maybe_unused]]float deltaSeconds)
{
	if (body->m_inverseMass <= 0.0f)
	{
		return;
	}

	Vec3 force = m_gravity * (1.0f / body->m_inverseMass);
	body->AddForce(force);
}