#include "Engine/Physics/Transform.hpp"

//-----------------------------------------------------------------------------------------------
Transform::Transform(Vec3 const& position, EulerAngles const& orientation, Vec3 const& scale) :
	m_position(position),
	m_orientation(orientation),
	m_scale(scale)
{
}