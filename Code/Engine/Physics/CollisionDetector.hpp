#pragma once
#include <vector>

//-----------------------------------------------------------------------------------------------
struct Contact3;
class ColliderBox;
class ColliderPlane;


//-----------------------------------------------------------------------------------------------
class CollisionDetector
{
public:
	static int DetectBox3AndPlane3(ColliderBox const* box, ColliderPlane const* plane, std::vector<Contact3>& outContacts);
	//static int DetectBox3AndBox3(ColliderBox const* boxA, ColliderBox const* boxB, std::vector<Contact3>& outContacts);
};