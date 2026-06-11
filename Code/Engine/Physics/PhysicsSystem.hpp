#pragma once
#include <vector>

//-----------------------------------------------------------------------------------------------
class Rigidbody3;
class Transform;

//-----------------------------------------------------------------------------------------------
struct PhysicsConfig {
	bool	m_isEnabled = true;
	bool    m_isUsingFixedTimeStep = true;
	float   m_fixedTimeStep = 0.008f;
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
	Rigidbody3* CreateRigidbody(Transform* transform, float mass = 1.f, bool useGravity=true);
	void DestroyRigidbody(Rigidbody3* rigidbody);

private:
	void PhysicsUpdate(float deltaSeconds);

public:
	PhysicsConfig m_config;
	float         m_accumulatedTime = 0.f;
	float         m_globalGrivity = -9.8f;
	float         m_globalDamping = 0.99f;

private:
	std::vector<Rigidbody3*> m_rigidbodies3D;
};