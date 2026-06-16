#include "Engine/Physics/CollisionDetector.hpp"
#include "Engine/Physics/Contact3.hpp"
#include "Engine/Physics/Colliders.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
int CollisionDetector::DetectBox3AndPlane3(ColliderBox const* box, ColliderPlane const* plane, std::vector<Contact3>& outContacts)
{
	if (!box || !plane || !box->m_box || !plane->m_plane) return 0;

	Plane3 const& p = *(plane->m_plane);

	Vec3 center = box->m_transform.GetTranslation3D();
	Vec3 iAxis = box->m_transform.GetIBasis3D().GetNormalized();
	Vec3 jAxis = box->m_transform.GetJBasis3D().GetNormalized();
	Vec3 kAxis = box->m_transform.GetKBasis3D().GetNormalized();
	Vec3 extents = box->m_box->m_halfDimensions;

	int contactCount = 0;

	float mults[2] = { 1.0f, -1.0f };
	for (int ix = 0; ix < 2; ++ix) {
		for (int iy = 0; iy < 2; ++iy) {
			for (int iz = 0; iz < 2; ++iz) {
				Vec3 vertexPos = center
					+ (iAxis * extents.x * mults[ix])
					+ (jAxis * extents.y * mults[iy])
					+ (kAxis * extents.z * mults[iz]);

				float vertexDistance = DotProduct3D(vertexPos, p.m_normal) - p.m_distance;

				if (vertexDistance <= 0.0f)
				{
					Contact3 contact;
					contact.m_body[0] = box->m_body;
					contact.m_body[1] = plane->m_body;

					contact.m_contactPoint = vertexPos;

					contact.m_contactNormal = p.m_normal;

					contact.m_penetration = -vertexDistance;

					contact.m_constactPhysicsMaterial.SetCombinedMaterial(*box->m_physicsMaterial, *plane->m_physicsMaterial);

					outContacts.push_back(contact);
					contactCount++;

					if (contactCount >= 4) return contactCount;
				}
			}
		}
	}

	return contactCount;
}
