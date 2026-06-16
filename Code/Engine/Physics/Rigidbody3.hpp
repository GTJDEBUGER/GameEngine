#pragma once
#include "Engine/Physics/Transform.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Quaternion.hpp"
#include "Engine/Math/Mat33.hpp"
#include "Engine/Math/Mat44.hpp"

class Rigidbody3
{
public:
	Rigidbody3(Transform* transform, float mass, bool useGravity);
	~Rigidbody3() = default;

	void Integrate(float deltaSeconds);

	void CalculateDerivedData();

	void AddForce(Vec3 const& force);
	void AddTorque(Vec3 const& torque);
	void AddForceAtPoint(Vec3 const& force, Vec3 const& worldPoint);

	void ClearAccumulators();

	void SetMass(float mass);
	void SetInertiaTensor(Mat33 const& inertiaTensor);
	void SetInertiaTensorByBox(Vec3 const& halfDimensions, float mass);

public:
	Transform* m_transform = nullptr;

	Vec3 m_position;
	Vec3 m_velocity;
	Vec3 m_forceAccumulator; 
	
	Vec3 m_acceleration;

	Quaternion m_orientation;
	Vec3 m_angularVelocity;
	Vec3 m_torqueAccumulator;

	float m_inverseMass = 1.0f;
	Mat33 m_inverseInertiaTensor;
	float m_linearDamping = 0.99f;
	float m_angularDamping = 0.99f;
	bool m_useGravity = true;

	Mat33 m_inverseInertiaTensorWorld;
	Mat44 m_transformMatrix;
};