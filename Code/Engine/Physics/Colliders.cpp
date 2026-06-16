#include "Engine/Physics/Colliders.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"

//-----------------------------------------------------------------------------------------------
Collider::Collider() {
	m_physicsMaterial = new PhysicsMaterial();
}

Collider::~Collider() {
	if (m_physicsMaterial) {
		delete m_physicsMaterial;
		m_physicsMaterial = nullptr;
	}
}

void Collider::CalculateInternals()
{
	if (m_body)
	{
		m_transform = m_body->m_transformMatrix;
		m_transform.Append(m_offset);
	}
	else
	{
		m_transform = m_offset;
	}
}

//-----------------------------------------------------------------------------------------------
ColliderBox::ColliderBox(OBB3* box) : m_box(box)
{
}

ColliderBox::~ColliderBox() {
	delete m_box;
	m_box = nullptr;
}

//-----------------------------------------------------------------------------------------------
ColliderPlane::ColliderPlane(Plane3* plane) : m_plane(plane)
{
}

ColliderPlane::~ColliderPlane() {
	delete m_plane;
	m_plane = nullptr;
}