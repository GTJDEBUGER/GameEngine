#include "Engine/Physics/Rigidbody3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <cmath>

//-----------------------------------------------------------------------------------------------
Rigidbody3::Rigidbody3(Transform* transform, float mass, bool useGravity) :
	m_transform(transform),
	m_useGravity(useGravity)
{
	SetMass(mass);
	m_position = m_transform->m_position;
	m_orientation = Quaternion(m_transform->m_orientation);

	SetInertiaTensorByBox(Vec3(0.5f, 0.5f, 0.5f), mass);
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::CalculateDerivedData()
{
	m_orientation.Normalize();

	Mat33 r = Mat33::MakeOrientation(m_orientation);

	Vec3 scale = m_transform ? m_transform->m_scale : Vec3(1.f, 1.f, 1.f);

	m_transformMatrix.m_values[Mat44::Ix] = r.m_values[Mat33::Ix] * scale.x;
	m_transformMatrix.m_values[Mat44::Iy] = r.m_values[Mat33::Iy] * scale.x;
	m_transformMatrix.m_values[Mat44::Iz] = r.m_values[Mat33::Iz] * scale.x;
	m_transformMatrix.m_values[Mat44::Iw] = 0.f;

	m_transformMatrix.m_values[Mat44::Jx] = r.m_values[Mat33::Jx] * scale.y;
	m_transformMatrix.m_values[Mat44::Jy] = r.m_values[Mat33::Jy] * scale.y;
	m_transformMatrix.m_values[Mat44::Jz] = r.m_values[Mat33::Jz] * scale.y;
	m_transformMatrix.m_values[Mat44::Jw] = 0.f;

	m_transformMatrix.m_values[Mat44::Kx] = r.m_values[Mat33::Kx] * scale.z;
	m_transformMatrix.m_values[Mat44::Ky] = r.m_values[Mat33::Ky] * scale.z;
	m_transformMatrix.m_values[Mat44::Kz] = r.m_values[Mat33::Kz] * scale.z;
	m_transformMatrix.m_values[Mat44::Kw] = 0.f;

	m_transformMatrix.m_values[Mat44::Tx] = m_position.x;
	m_transformMatrix.m_values[Mat44::Ty] = m_position.y;
	m_transformMatrix.m_values[Mat44::Tz] = m_position.z;
	m_transformMatrix.m_values[Mat44::Tw] = 1.f;

	Mat33 rT = r.GetTranspose();
	Mat33 temp = r;
	temp.Append(m_inverseInertiaTensor); 
	temp.Append(rT); 
	m_inverseInertiaTensorWorld = temp;
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::Integrate(float deltaSeconds)
{
	if (!m_useGravity && m_inverseMass <= 0.0f) return;

	m_acceleration = Vec3();
	m_acceleration += m_forceAccumulator * m_inverseMass;

	Vec3 angularAcceleration = m_inverseInertiaTensorWorld.TransformVectorQuantity3D(m_torqueAccumulator);

	m_velocity += m_acceleration * deltaSeconds;
	m_angularVelocity += angularAcceleration * deltaSeconds;

	m_velocity *= powf(m_linearDamping, deltaSeconds);
	m_angularVelocity *= powf(m_angularDamping, deltaSeconds);

	m_position += m_velocity * deltaSeconds;

	m_orientation.AddScaledVector(m_angularVelocity, deltaSeconds);
	m_orientation.Normalize();

	CalculateDerivedData();
	ClearAccumulators();
	
	if (m_transform) {
		m_transform->m_position = m_position;
		m_transform->m_orientation = m_orientation.GetAsEulerAngles();
	}
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::AddForce(Vec3 const& force)
{
	m_forceAccumulator += force;
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::AddTorque(Vec3 const& torque)
{
	m_torqueAccumulator += torque;
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::AddForceAtPoint(Vec3 const& force, Vec3 const& worldPoint)
{
	Vec3 pt = worldPoint - m_position;
	m_forceAccumulator += force;
	m_torqueAccumulator += CrossProduct3D(pt, force);
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::ClearAccumulators()
{
	m_forceAccumulator = Vec3(0.f, 0.f, 0.f);
	m_torqueAccumulator = Vec3(0.f, 0.f, 0.f);
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::SetMass(float mass)
{
	if (mass == 0.0f) m_inverseMass = 0.0f;
	else m_inverseMass = 1.0f / mass;
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::SetInertiaTensor(Mat33 const& inertiaTensor)
{
	m_inverseInertiaTensor = inertiaTensor.GetInverse();
}

//-----------------------------------------------------------------------------------------------
void Rigidbody3::SetInertiaTensorByBox(Vec3 const& halfDimensions, float mass)
{
	float hx = halfDimensions.x;
	float hy = halfDimensions.y;
	float hz = halfDimensions.z;

	float ix = (1.0f / 3.0f) * mass * (hy * hy + hz * hz);
	float iy = (1.0f / 3.0f) * mass * (hx * hx + hz * hz);
	float iz = (1.0f / 3.0f) * mass * (hx * hx + hy * hy);

	float inertiaValues[9] = {
		ix, 0.f, 0.f,
		0.f, iy, 0.f,
		0.f, 0.f, iz
	};
	SetInertiaTensor(Mat33(inertiaValues));
}