#include "Engine/Physics/ContactResolver.hpp"
#include "Engine/Physics/Contact3.hpp"
#include "Engine/Physics/Rigidbody3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <cmath>

//-----------------------------------------------------------------------------------------------
void ContactResolver::ResolveContacts(std::vector<Contact3>& contacts, float deltaSeconds)
{
	if (contacts.empty()) return;

	for (Contact3& contact : contacts) {
		contact.CalculateInternals(deltaSeconds);
	}

	int velocityIterations = (int)contacts.size() * 2;
	for (int i = 0; i < velocityIterations; ++i) {
		float maxDesiredVelocity = 0.001f;
		int maxIndex = -1;

		for (size_t j = 0; j < contacts.size(); ++j) {
			if (contacts[j].m_desiredDeltaVelocity > maxDesiredVelocity) {
				maxDesiredVelocity = contacts[j].m_desiredDeltaVelocity;
				maxIndex = (int)j;
			}
		}

		if (maxIndex < 0) break;

		ResolveVelocity(contacts[maxIndex], deltaSeconds);

		for (Contact3& contact : contacts) {
			contact.CalculateInternals(deltaSeconds);
		}
	}

	ResolveInterpenetration(contacts, deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void ContactResolver::ResolveVelocity(Contact3& contact, float deltaSeconds)
{
	(void)deltaSeconds;
	Rigidbody3* body0 = contact.m_body[0];
	Rigidbody3* body1 = contact.m_body[1];

	Vec3 r0 = contact.m_relativeContactPosition[0];
	Vec3 r1(0.f, 0.f, 0.f);
	if (body1) r1 = contact.m_relativeContactPosition[1];

	Mat33 inverseInertiaTensor0 = body0->m_inverseInertiaTensorWorld;
	Vec3 torquePerUnitImpulseX = CrossProduct3D(r0, contact.m_contactNormal);
	Vec3 rotationPerUnitImpulseX = inverseInertiaTensor0.TransformVectorQuantity3D(torquePerUnitImpulseX);
	Vec3 velocityPerUnitImpulseX = CrossProduct3D(rotationPerUnitImpulseX, r0);

	float linearInverseMass = body0->m_inverseMass;
	if (body1) linearInverseMass += body1->m_inverseMass;

	float deltaVelocityNormal = linearInverseMass + DotProduct3D(velocityPerUnitImpulseX, contact.m_contactNormal);

	if (body1) {
		Mat33 inverseInertiaTensor1 = body1->m_inverseInertiaTensorWorld;
		Vec3 torque1X = CrossProduct3D(r1, contact.m_contactNormal);
		Vec3 rotation1X = inverseInertiaTensor1.TransformVectorQuantity3D(torque1X);
		Vec3 velocity1X = CrossProduct3D(rotation1X, r1);
		deltaVelocityNormal += DotProduct3D(velocity1X, contact.m_contactNormal);
	}

	float impulseNormal = contact.m_desiredDeltaVelocity / deltaVelocityNormal;
	Vec3 impulseContactSpace(impulseNormal, 0.f, 0.f);

	float planarVelocity = sqrtf(contact.m_contactVelocity.y * contact.m_contactVelocity.y +
		contact.m_contactVelocity.z * contact.m_contactVelocity.z);

	if (planarVelocity > 0.001f) {
		Vec3 tangentDirContact(0.f, contact.m_contactVelocity.y / planarVelocity, contact.m_contactVelocity.z / planarVelocity);
		Vec3 tangentDirWorld = contact.m_contactToWorld.TransformVectorQuantity3D(tangentDirContact);

		Vec3 torqueT0 = CrossProduct3D(r0, tangentDirWorld);
		Vec3 rotT0 = inverseInertiaTensor0.TransformVectorQuantity3D(torqueT0);
		Vec3 velT0 = CrossProduct3D(rotT0, r0);
		float deltaVelocityTangent = linearInverseMass + DotProduct3D(velT0, tangentDirWorld);

		if (body1) {
			Mat33 inverseInertiaTensor1 = body1->m_inverseInertiaTensorWorld;
			Vec3 torqueT1 = CrossProduct3D(r1, tangentDirWorld);
			Vec3 rotT1 = inverseInertiaTensor1.TransformVectorQuantity3D(torqueT1);
			Vec3 velT1 = CrossProduct3D(rotT1, r1);
			deltaVelocityTangent += DotProduct3D(velT1, tangentDirWorld);
		}

		float frictionImpulse = -planarVelocity / deltaVelocityTangent;
		float maxFriction = contact.m_constactPhysicsMaterial.m_friction * impulseNormal;

		if (frictionImpulse < -maxFriction) frictionImpulse = -maxFriction;

		impulseContactSpace.y = frictionImpulse * tangentDirContact.y;
		impulseContactSpace.z = frictionImpulse * tangentDirContact.z;
	}

	Vec3 impulseWorld = contact.m_contactToWorld.TransformVectorQuantity3D(impulseContactSpace);

	body0->m_velocity += impulseWorld * body0->m_inverseMass;
	body0->m_angularVelocity += inverseInertiaTensor0.TransformVectorQuantity3D(CrossProduct3D(r0, impulseWorld));

	if (body1) {
		body1->m_velocity -= impulseWorld * body1->m_inverseMass;
		Mat33 inverseInertiaTensor1 = body1->m_inverseInertiaTensorWorld;
		body1->m_angularVelocity -= inverseInertiaTensor1.TransformVectorQuantity3D(CrossProduct3D(r1, impulseWorld));
	}
}

//-----------------------------------------------------------------------------------------------
void ContactResolver::ResolveInterpenetration(std::vector<Contact3>& contacts, float deltaSeconds)
{
	(void)deltaSeconds;
	int positionIterations = (int)contacts.size() * 4;

	for (int i = 0; i < positionIterations; ++i) {
		float maxPenetration = 0.001f;
		int maxIndex = -1;

		for (size_t j = 0; j < contacts.size(); ++j) {
			if (contacts[j].m_penetration > maxPenetration) {
				maxPenetration = contacts[j].m_penetration;
				maxIndex = (int)j;
			}
		}

		if (maxIndex < 0) break;

		Contact3& c = contacts[maxIndex];
		Rigidbody3* body0 = c.m_body[0];
		Rigidbody3* body1 = c.m_body[1];

		float linearInertia0 = body0->m_inverseMass;
		float linearInertia1 = body1 ? body1->m_inverseMass : 0.0f;

		Vec3 r0 = c.m_relativeContactPosition[0];
		Vec3 angularInertiaWorld0 = CrossProduct3D(r0, c.m_contactNormal);
		angularInertiaWorld0 = body0->m_inverseInertiaTensorWorld.TransformVectorQuantity3D(angularInertiaWorld0);
		Vec3 velocityPerUnitImpulse0 = CrossProduct3D(angularInertiaWorld0, r0);
		float angularInertia0 = DotProduct3D(velocityPerUnitImpulse0, c.m_contactNormal);

		float angularInertia1 = 0.0f;
		Vec3 r1(0.f, 0.f, 0.f);
		Vec3 angularInertiaWorld1(0.f, 0.f, 0.f);
		if (body1) {
			r1 = c.m_relativeContactPosition[1];
			angularInertiaWorld1 = CrossProduct3D(r1, c.m_contactNormal);
			angularInertiaWorld1 = body1->m_inverseInertiaTensorWorld.TransformVectorQuantity3D(angularInertiaWorld1);
			Vec3 velocityPerUnitImpulse1 = CrossProduct3D(angularInertiaWorld1, r1);
			angularInertia1 = DotProduct3D(velocityPerUnitImpulse1, c.m_contactNormal);
		}

		float totalInertia = linearInertia0 + linearInertia1 + angularInertia0 + angularInertia1;
		if (totalInertia <= 0.0f) continue;

		float inverseInertia = 1.0f / totalInertia;

		float linearMove0 = c.m_penetration * linearInertia0 * inverseInertia;
		float linearMove1 = -c.m_penetration * linearInertia1 * inverseInertia;
		float angularMove0 = c.m_penetration * angularInertia0 * inverseInertia;
		float angularMove1 = -c.m_penetration * angularInertia1 * inverseInertia;

		const float limit = 0.2f;
		if (angularMove0 > limit) {
			linearMove0 += (angularMove0 - limit);
			angularMove0 = limit;
		}
		if (angularMove1 < -limit) {
			linearMove1 += (angularMove1 + limit);
			angularMove1 = -limit;
		}

		Vec3 move0 = c.m_contactNormal * linearMove0;
		Vec3 move1 = c.m_contactNormal * linearMove1;

		Vec3 rotation0(0.f, 0.f, 0.f);
		if (angularInertia0 > 0.0f) {
			Vec3 targetAngularDirection = angularInertiaWorld0 * (1.0f / angularInertia0);
			rotation0 = targetAngularDirection * angularMove0;
		}

		Vec3 rotation1(0.f, 0.f, 0.f);
		if (body1 && angularInertia1 > 0.0f) {
			Vec3 targetAngularDirection = angularInertiaWorld1 * (1.0f / angularInertia1);
			rotation1 = targetAngularDirection * angularMove1;
		}

		body0->m_position += move0;
		body0->m_orientation.AddScaledVector(rotation0, 1.0f);
		body0->m_orientation.Normalize();
		body0->CalculateDerivedData();

		if (body1) {
			body1->m_position += move1;
			body1->m_orientation.AddScaledVector(rotation1, 1.0f);
			body1->m_orientation.Normalize();
			body1->CalculateDerivedData();
		}

		for (size_t j = 0; j < contacts.size(); ++j) {
			if (contacts[j].m_body[0] == body0) {
				Vec3 r = contacts[j].m_relativeContactPosition[0];
				Vec3 deltaPos = move0 + CrossProduct3D(rotation0, r);
				contacts[j].m_penetration -= DotProduct3D(deltaPos, contacts[j].m_contactNormal);
			}
			else if (contacts[j].m_body[0] == body1) {
				Vec3 r = contacts[j].m_relativeContactPosition[0];
				Vec3 deltaPos = move1 + CrossProduct3D(rotation1, r);
				contacts[j].m_penetration -= DotProduct3D(deltaPos, contacts[j].m_contactNormal);
			}

			if (contacts[j].m_body[1]) {
				if (contacts[j].m_body[1] == body0) {
					Vec3 r = contacts[j].m_relativeContactPosition[1];
					Vec3 deltaPos = move0 + CrossProduct3D(rotation0, r);
					contacts[j].m_penetration += DotProduct3D(deltaPos, contacts[j].m_contactNormal);
				}
				else if (contacts[j].m_body[1] == body1) {
					Vec3 r = contacts[j].m_relativeContactPosition[1];
					Vec3 deltaPos = move1 + CrossProduct3D(rotation1, r);
					contacts[j].m_penetration += DotProduct3D(deltaPos, contacts[j].m_contactNormal);
				}
			}
		}
	}
}