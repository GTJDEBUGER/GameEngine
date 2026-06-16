#include "Engine/Physics/Contact3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Physics/Rigidbody3.hpp"
#include "Engine/Physics/PhysicsSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include <cmath>

//-----------------------------------------------------------------------------------------------
void Contact3::CalculateContactBasis()
{
	Vec3 contactTangent[2];

	if (std::abs(m_contactNormal.x) > std::abs(m_contactNormal.y))
	{
		float s = 1.0f / sqrtf(m_contactNormal.z * m_contactNormal.z +
			m_contactNormal.x * m_contactNormal.x);

		contactTangent[0].x = m_contactNormal.z * s;
		contactTangent[0].y = 0.0f;
		contactTangent[0].z = -m_contactNormal.x * s;

		contactTangent[1].x = m_contactNormal.y * contactTangent[0].z;
		contactTangent[1].y = m_contactNormal.z * contactTangent[0].x -
			m_contactNormal.x * contactTangent[0].z;
		contactTangent[1].z = -m_contactNormal.y * contactTangent[0].x;
	}
	else
	{
		float s = 1.0f / sqrtf(m_contactNormal.z * m_contactNormal.z +
			m_contactNormal.y * m_contactNormal.y);

		contactTangent[0].x = 0.0f;
		contactTangent[0].y = -m_contactNormal.z * s;
		contactTangent[0].z = m_contactNormal.y * s;

		contactTangent[1].x = m_contactNormal.y * contactTangent[0].z -
			m_contactNormal.z * contactTangent[0].y;
		contactTangent[1].y = -m_contactNormal.x * contactTangent[0].z;
		contactTangent[1].z = m_contactNormal.x * contactTangent[0].y;
	}

	m_contactToWorld = Mat33(m_contactNormal, contactTangent[0], contactTangent[1]);
}

//-----------------------------------------------------------------------------------------------
void Contact3::CalculateInternals(float deltaSeconds)
{
	CalculateContactBasis();

	m_relativeContactPosition[0] = m_contactPoint - m_body[0]->m_position;
	if (m_body[1]) {
		m_relativeContactPosition[1] = m_contactPoint - m_body[1]->m_position;
	}

	Vec3 vel0 = m_body[0]->m_velocity + CrossProduct3D(m_body[0]->m_angularVelocity, m_relativeContactPosition[0]);

	Vec3 vel1(0.f, 0.f, 0.f);
	if (m_body[1]) {
		vel1 = m_body[1]->m_velocity + CrossProduct3D(m_body[1]->m_angularVelocity, m_relativeContactPosition[1]);
	}

	Vec3 relativeVelocity = vel0 - vel1;

	Mat33 contactToWorldTranspose = m_contactToWorld.GetTranspose();
	m_contactVelocity = contactToWorldTranspose.TransformVectorQuantity3D(relativeVelocity);

	Vec3 acc0 = m_body[0]->m_acceleration;
	Vec3 acc1 = m_body[1] ? m_body[1]->m_acceleration : Vec3(0.f, 0.f, 0.f);
	Vec3 relAcc = acc0 - acc1;

	float accVelocity = DotProduct3D(relAcc, m_contactNormal) * deltaSeconds;

	float restitutionToUse = m_constactPhysicsMaterial.m_restitution;

	if (std::abs(m_contactVelocity.x) < g_engine->m_physics->m_config.m_sleepVelocityThreshold) {
		restitutionToUse = 0.0f;
	}

	m_desiredDeltaVelocity = -m_contactVelocity.x - restitutionToUse * (m_contactVelocity.x - accVelocity);
}