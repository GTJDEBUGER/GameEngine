#pragma once
#include "Engine/Core/XmlUtils.hpp"
#include <string>
#include <map>

//-----------------------------------------------------------------------------------------------
class NamedStrings {
public:
	NamedStrings() = default;
	~NamedStrings() = default;

	void PopulateFromXmlElementAttributes(TinyXMLElement const& element);
	void SetValue(std::string const& keyName, std::string const& newValue);
	std::string GetValue(std::string const& keyname, std::string const& defaultValue) const;
	bool GetValue(std::string const& keyname, bool defaultValue) const;
	int GetValue(std::string const& keyname, int defaultValue) const;
	float GetValue(std::string const& keyname, float defaultValue) const;
	std::string GetValue(std::string const& keyname, char const* defaultValue) const;
	Rgba8 GetValue(std::string const& keyname, Rgba8 const& defaultValue) const;
	Vec2 GetValue(std::string const& keyname, Vec2 const& defaultValue) const;
	IntVec2 GetValue(std::string const& keyname, IntVec2 const& defaultValue) const;

private:
	std::map<std::string, std::string> m_keyValuePairs;

};