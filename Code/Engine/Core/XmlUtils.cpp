#include "Engine/Core/XmlUtils.hpp"

//-----------------------------------------------------------------------------------------------
int ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, int defaultValue) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return std::atoi(valFromXML);
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
char ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, char defaultValue) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return valFromXML[0];
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
bool ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, bool defaultValue) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return valFromXML[0] == 't' || valFromXML[0] == 'T';
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
float ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, float defaultValue) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return static_cast<float>(std::atof(valFromXML));
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
Rgba8 ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, Rgba8 const& defaultValue) {
	Rgba8 retVal = defaultValue;
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		retVal.SetFromText(valFromXML);
	return retVal;
}

//-----------------------------------------------------------------------------------------------
Vec2 ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, Vec2 const& defaultValue) {
	Vec2 retVal = defaultValue;
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		retVal.SetFromText(valFromXML);
	return retVal;
}

//-----------------------------------------------------------------------------------------------
IntVec2 ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, IntVec2 const& defaultValue) {
	IntVec2 retVal = defaultValue;
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		retVal.SetFromText(valFromXML);
	return retVal;
}

//-----------------------------------------------------------------------------------------------
std::string ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, std::string const& defaultValue) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return valFromXML;
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
std::string ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, char const* defaultValue) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return valFromXML;
	return defaultValue;
}

//-----------------------------------------------------------------------------------------------
Strings ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, Strings const& defaultValue, char delimiter) {
	const char* valFromXML = element.Attribute(attributeName);
	if (valFromXML != nullptr)
		return SplitStringOnDelimiter(valFromXML, delimiter);
	return defaultValue;
}