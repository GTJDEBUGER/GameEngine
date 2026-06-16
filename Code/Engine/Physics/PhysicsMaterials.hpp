#pragma once

//-----------------------------------------------------------------------------------------------
enum class PhysicsCombineMode
{
	MINIMUM, 
	MUTIPLE,
	MAXIMUM,
	AVERAGE
};

//-----------------------------------------------------------------------------------------------
struct PhysicsMaterial
{
public:
	float m_restitution = 0.2f;
	float m_friction = 0.2f;

	PhysicsCombineMode m_combineMode = PhysicsCombineMode::AVERAGE;

public:
	PhysicsMaterial(
		PhysicsCombineMode m_combineMode=PhysicsCombineMode::AVERAGE, 
		float restitution = 0.2f, 
		float friction = 0.2f
	);
	void SetCombinedMaterial(PhysicsMaterial const& a, PhysicsMaterial const& b);
};