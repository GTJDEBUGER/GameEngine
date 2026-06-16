#include "Engine/Physics/ForceRegistry.hpp"
#include "Engine/Physics/ForceGenerators.hpp"

//-----------------------------------------------------------------------------------------------
void ForceRegistry::Add(Rigidbody3* body, ForceGenerator* fg)
{
	ForceRegistration registration;
	registration.body = body;
	registration.fg = fg;
	m_registrations.push_back(registration);
}

//-----------------------------------------------------------------------------------------------
void ForceRegistry::Remove(Rigidbody3* body, ForceGenerator* fg)
{
	for (auto it = m_registrations.begin(); it != m_registrations.end(); ++it)
	{
		if (it->body == body && it->fg == fg)
		{
			m_registrations.erase(it);
			return;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void ForceRegistry::Clear()
{
	m_registrations.clear();
}

//-----------------------------------------------------------------------------------------------
void ForceRegistry::UpdateForces(float deltaSeconds)
{
	for (auto& reg : m_registrations)
	{
		if (reg.body && reg.fg)
		{
			reg.fg->UpdateForce(reg.body, deltaSeconds);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void ForceRegistry::RemoveBody(Rigidbody3* body)
{
	for (auto it = m_registrations.begin(); it != m_registrations.end(); )
	{
		if (it->body == body)
		{
			it = m_registrations.erase(it);
		}
		else
		{
			++it;
		}
	}
}