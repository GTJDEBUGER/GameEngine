#include "Engine/Core/NamedStrings.hpp"

//-----------------------------------------------------------------------------------------------
void NamedStrings::PopulateFromXmlElementAttributes(TinyXMLElement const& element) {
	for (TinyXMLAttribute const* i = element.FirstAttribute(); i != nullptr; i = i->Next()) {
		m_keyValuePairs[i->Name()] = i->Value();
	}
}

//-----------------------------------------------------------------------------------------------
void NamedStrings::SetValue(std::string const& keyName, std::string const& newValue) {
	m_keyValuePairs[keyName] = newValue;
}

//-----------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue(std::string const& keyname, std::string const& defaultValue) const{
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		return m_keyValuePairs.at(keyname);
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
bool NamedStrings::GetValue(std::string const& keyname, bool defaultValue) const {
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		char firstChar = m_keyValuePairs.at(keyname)[0];
		return firstChar == 't' || firstChar == 'T';
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
int NamedStrings::GetValue(std::string const& keyname, int defaultValue) const {
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		return std::atoi(m_keyValuePairs.at(keyname).data());
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
float NamedStrings::GetValue(std::string const& keyname, float defaultValue) const {
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		return static_cast<float>(std::atof(m_keyValuePairs.at(keyname).data()));
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue(std::string const& keyname, char const* defaultValue) const {
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		return m_keyValuePairs.at(keyname);
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
Rgba8 NamedStrings::GetValue(std::string const& keyname, Rgba8 const& defaultValue) const {
	Rgba8 retVal = defaultValue;
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		retVal.SetFromText(m_keyValuePairs.at(keyname).data());
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
Vec2 NamedStrings::GetValue(std::string const& keyname, Vec2 const& defaultValue) const {
	Vec2 retVal = defaultValue;
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		retVal.SetFromText(m_keyValuePairs.at(keyname).data());
	}
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
IntVec2 NamedStrings::GetValue(std::string const& keyname, IntVec2 const& defaultValue) const {
	IntVec2 retVal = defaultValue;
	if (m_keyValuePairs.find(keyname) != m_keyValuePairs.end()) {
		retVal.SetFromText(m_keyValuePairs.at(keyname).data());
	}
	return defaultValue;
}