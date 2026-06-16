#pragma once
#include <vector>

//-----------------------------------------------------------------------------------------------
class Rigidbody3;
class Transform;
class GravityGenerator;
class Collider;
class ForceRegistry;
class ContactResolver;

//-----------------------------------------------------------------------------------------------
struct PhysicsConfig {
	bool	m_isEnabled = true;
	bool    m_isUsingFixedTimeStep = true;
	float   m_fixedTimeStep = 0.008f;
	float   m_sleepVelocityThreshold = 0.01f;
};

//-----------------------------------------------------------------------------------------------
class PhysicsSystem
{
public:
	PhysicsSystem(PhysicsConfig const& config);
	~PhysicsSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void Update(float deltaSeconds);
	Rigidbody3* CreateRigidbody(Transform* transform, float mass = 1.f, bool useGravity = true);
	void DeleteRigidbody(Rigidbody3* rigidbody);
	void AddCollider(Collider* collider);
	void RemoveCollider(Collider* collider);

private:
	void PhysicsUpdate(float deltaSeconds);

public:
	PhysicsConfig            m_config;
	float                    m_accumulatedTime  = 0.f;
	float                    m_globalDamping    = 0.99f;
 					         
   	ForceRegistry*           m_forceRegistry;
	GravityGenerator*        m_gravityGenerator = nullptr;
	ContactResolver*         m_contactResolver  = nullptr;

private:
	std::vector<Rigidbody3*> m_rigidbodies3D;
	std::vector<Collider*>   m_colliders;
};