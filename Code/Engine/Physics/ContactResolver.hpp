#pragma once
#include <vector>

struct Contact3;

class ContactResolver
{
public:
	ContactResolver() = default;
	~ContactResolver() = default;

	void ResolveContacts(std::vector<Contact3>& contacts, float deltaSeconds);

private:
	void ResolveVelocity(Contact3& contact, float deltaSeconds);
	void ResolveInterpenetration(std::vector<Contact3>& contacts, float deltaSeconds);
};