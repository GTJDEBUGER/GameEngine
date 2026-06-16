#pragma once
#include <vector>

//-----------------------------------------------------------------------------------------------
class Rigidbody3;
class ForceGenerator;

//-----------------------------------------------------------------------------------------------
struct ForceRegistration
{
	Rigidbody3* body = nullptr;
	ForceGenerator* fg = nullptr;
};

//-----------------------------------------------------------------------------------------------
class ForceRegistry
{
public:
	ForceRegistry() = default;
	~ForceRegistry() = default;

	void Add(Rigidbody3* body, ForceGenerator* fg);
	void Remove(Rigidbody3* body, ForceGenerator* fg);
	void Clear();

	void UpdateForces(float deltaSeconds);
	void RemoveBody(Rigidbody3* body);

protected:
	std::vector<ForceRegistration> m_registrations;
};