#include "Engine/Physics/PhysicsMaterials.hpp"
#include <cmath>

//-----------------------------------------------------------------------------------------------
PhysicsMaterial::PhysicsMaterial(PhysicsCombineMode combineMode, float restitution, float friction) :
	m_combineMode(combineMode),
	m_restitution(restitution),
	m_friction(friction)
{
}

//-----------------------------------------------------------------------------------------------
void PhysicsMaterial::SetCombinedMaterial(PhysicsMaterial const& a, PhysicsMaterial const& b)
{
	PhysicsCombineMode blendMode = (int)a.m_combineMode > (int)b.m_combineMode ? a.m_combineMode : b.m_combineMode;
	switch (blendMode) {
	case PhysicsCombineMode::MUTIPLE:
		m_restitution = a.m_restitution * b.m_restitution;
		m_friction = a.m_friction * b.m_friction;
		break;
	case PhysicsCombineMode::AVERAGE:
		m_restitution = (a.m_restitution + b.m_restitution) / 2.f;
		m_friction = (a.m_friction + b.m_friction) / 2.f;
		break;
	case PhysicsCombineMode::MINIMUM:
		m_restitution = std::fmin(a.m_restitution, b.m_restitution);
		m_friction = std::fmin(a.m_friction, b.m_friction);
		break;
	case PhysicsCombineMode::MAXIMUM:
		m_restitution = std::fmax(a.m_restitution, b.m_restitution);
		m_friction = std::fmax(a.m_friction, b.m_friction);
		break;
	default:
		break;
	}
}