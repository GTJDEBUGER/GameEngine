#include "Engine/Physics/PhysicsSystem.hpp"
#include "Engine/Physics/Rigidbody3.hpp"
#include "Engine/Physics/Transform.hpp"

//-----------------------------------------------------------------------------------------------
PhysicsSystem::PhysicsSystem(PhysicsConfig const& config) :
	m_config(config)
{
}

//-----------------------------------------------------------------------------------------------
PhysicsSystem::~PhysicsSystem() {
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::Startup() {
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::Shutdown() {
	for (int i = 0; i < (int)m_rigidbodies3D.size(); i++) {
		delete m_rigidbodies3D[i];
		m_rigidbodies3D[i] = nullptr;
	}
	m_rigidbodies3D.clear();
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::BeginFrame() {
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::EndFrame() {
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::Update(float deltaSeconds) {
	if (m_config.m_isUsingFixedTimeStep) {
		m_accumulatedTime += deltaSeconds;
		while (m_accumulatedTime >= m_config.m_fixedTimeStep) {
			PhysicsUpdate(m_config.m_fixedTimeStep);
			m_accumulatedTime -= m_config.m_fixedTimeStep;
		}
	}
	else {
		PhysicsUpdate(deltaSeconds);
	}
}

//-----------------------------------------------------------------------------------------------
Rigidbody3* PhysicsSystem::CreateRigidbody(Transform* transform, float mass, bool useGravity) {
	for (int i = 0; i < (int)m_rigidbodies3D.size(); i++) {
		if (m_rigidbodies3D[i] == nullptr) {
			m_rigidbodies3D[i] = new Rigidbody3(transform, mass, useGravity);
			return m_rigidbodies3D[i];
		}
	}

	Rigidbody3* newRigidbody = new Rigidbody3(transform, mass, useGravity);
	m_rigidbodies3D.push_back(newRigidbody);
	return newRigidbody;
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::DestroyRigidbody(Rigidbody3* rigidbody) {
	for (int i = 0; i < (int)m_rigidbodies3D.size(); i++) {
		if (m_rigidbodies3D[i] == rigidbody) {
			delete m_rigidbodies3D[i];
			m_rigidbodies3D[i] = nullptr;
			return;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::PhysicsUpdate(float deltaSeconds) {
	for (Rigidbody3* rb : m_rigidbodies3D) {
		if (rb == nullptr) continue;

		if (rb->m_useGravity) {
			rb->m_netForce += Vec3(0.f, 0.f, m_globalGrivity * rb->m_mass);
		}

		rb->m_acceleration = rb->m_netForce / rb->m_mass;

		rb->m_velocity += rb->m_acceleration * deltaSeconds;

		rb->m_position += rb->m_velocity * deltaSeconds;

		rb->m_velocity *= powf(m_globalDamping, deltaSeconds);

		rb->m_netForce = Vec3(0.f, 0.f, 0.f);

		if (rb->m_transform) {
			rb->m_transform->m_position = rb->m_position;
		}
	}
}