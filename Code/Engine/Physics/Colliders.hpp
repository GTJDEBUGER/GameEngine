#pragma once
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Physics/Rigidbody3.hpp"
#include "Engine/Physics/PhysicsMaterials.hpp"

//-----------------------------------------------------------------------------------------------
struct Plane3;
struct OBB3;

//-----------------------------------------------------------------------------------------------
class Collider
{
public:
	Collider();
	virtual ~Collider();

	void CalculateInternals();

public:
	Rigidbody3* m_body = nullptr;
	PhysicsMaterial* m_physicsMaterial;
	Mat44 m_offset;
	Mat44 m_transform;
};

//-----------------------------------------------------------------------------------------------
class ColliderBox : public Collider
{
public:
	ColliderBox(OBB3* box);
	virtual ~ColliderBox() override;
public:
	OBB3* m_box;
};

//-----------------------------------------------------------------------------------------------
class ColliderPlane : public Collider
{
public:
	ColliderPlane(Plane3* plane);
	virtual ~ColliderPlane() override;

public:
	Plane3* m_plane;
};