#include "Engine/Physics/PhysicsSystem.hpp"
#include "Engine/Physics/Rigidbody3.hpp"
#include "Engine/Physics/Transform.hpp"
#include "Engine/Physics/ForceGenerators.hpp"
#include "Engine/Physics/ForceRegistry.hpp"
#include "Engine/Physics/Colliders.hpp"
#include "Engine/Physics/Contact3.hpp"
#include "Engine/Physics/CollisionDetector.hpp"
#include "Engine/Physics/ContactResolver.hpp"

//-----------------------------------------------------------------------------------------------
PhysicsSystem::PhysicsSystem(PhysicsConfig const& config) :
	m_config(config)
{
}

//-----------------------------------------------------------------------------------------------
PhysicsSystem::~PhysicsSystem()
{
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::Startup()
{
	m_forceRegistry = new ForceRegistry();
	m_gravityGenerator = new GravityGenerator(Vec3(0.f, 0.f, -9.8f));
	m_contactResolver = new ContactResolver();
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::Shutdown()
{
	m_forceRegistry->Clear();
	delete m_forceRegistry;
	m_forceRegistry = nullptr;

	if (m_gravityGenerator) {
		delete m_gravityGenerator;
		m_gravityGenerator = nullptr;
	}

	for (int i = 0; i < (int)m_colliders.size(); i++) {
		if (m_colliders[i] != nullptr) {
			delete m_colliders[i];
			m_colliders[i] = nullptr;
		}
	}
	m_colliders.clear();

	for (int i = 0; i < (int)m_rigidbodies3D.size(); i++) {
		if (m_rigidbodies3D[i] != nullptr) {
			delete m_rigidbodies3D[i];
			m_rigidbodies3D[i] = nullptr;
		}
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
void PhysicsSystem::Update(float deltaSeconds)
{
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
Rigidbody3* PhysicsSystem::CreateRigidbody(Transform* transform, float mass, bool useGravity)
{
	Rigidbody3* newRigidbody = nullptr;

	for (int i = 0; i < (int)m_rigidbodies3D.size(); i++) {
		if (m_rigidbodies3D[i] == nullptr) {
			m_rigidbodies3D[i] = new Rigidbody3(transform, mass, useGravity);
			newRigidbody = m_rigidbodies3D[i];
			break;
		}
	}

	if (!newRigidbody) {
		newRigidbody = new Rigidbody3(transform, mass, useGravity);
		m_rigidbodies3D.push_back(newRigidbody);
	}

	newRigidbody->m_linearDamping = m_globalDamping;

	if (useGravity && m_gravityGenerator) {
		m_forceRegistry->Add(newRigidbody, m_gravityGenerator);
	}

	return newRigidbody;
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::DeleteRigidbody(Rigidbody3* rigidbody)
{
	if (!rigidbody) return;

	m_forceRegistry->RemoveBody(rigidbody);

	for (int i = 0; i < (int)m_rigidbodies3D.size(); i++) {
		if (m_rigidbodies3D[i] == rigidbody) {
			delete m_rigidbodies3D[i];
			m_rigidbodies3D[i] = nullptr;
			return;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::AddCollider(Collider* collider)
{
	if (!collider) return;

	for (Collider* col : m_colliders) {
		if (col == collider) {
			return;
		}
	}

	for (int i = 0; i < (int)m_colliders.size(); i++) {
		if (m_colliders[i] == nullptr) {
			m_colliders[i] = collider;
			return;
		}
	}
	m_colliders.push_back(collider);
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::RemoveCollider(Collider* collider)
{
	if (!collider) return;

	for (int i = 0; i < (int)m_colliders.size(); i++) {
		if (m_colliders[i] == collider) {
			m_colliders[i] = nullptr;
			return;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void PhysicsSystem::PhysicsUpdate(float deltaSeconds)
{
	m_forceRegistry->UpdateForces(deltaSeconds);

	for (Rigidbody3* rb : m_rigidbodies3D) {
		if (rb != nullptr) {
			rb->Integrate(deltaSeconds);
		}
	}

	for (Collider* col : m_colliders) {
		if (col != nullptr) {
			col->CalculateInternals();
		}
	}

	std::vector<Contact3> contacts;

	for (Collider* col : m_colliders) {
		if (!col) continue;
		ColliderBox* box = dynamic_cast<ColliderBox*>(col);
		if (box) {
			for (Collider* other : m_colliders) {
				ColliderPlane* plane = dynamic_cast<ColliderPlane*>(other);
				if (plane) {
					CollisionDetector::DetectBox3AndPlane3(box, plane, contacts);
				}
			}
		}
	}

	m_contactResolver->ResolveContacts(contacts, deltaSeconds);
}