#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "ThirdParty/TinyXML2/tinyxml2.h"
#include <string>

typedef tinyxml2::XMLDocument  TinyXMLDocument;
typedef tinyxml2::XMLElement   TinyXMLElement;
typedef tinyxml2::XMLAttribute TinyXMLAttribute;
typedef tinyxml2::XMLError     TinyXMLError;

int ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, int defaultValue);
char ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, char defaultValue);
bool ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, bool defaultValue);
float ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, float defaultValue);
Rgba8 ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, Rgba8 const& defaultValue);
Vec2 ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, Vec2 const& defaultValue);
IntVec2 ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, IntVec2 const& defaultValue);
std::string ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, std::string const& defaultValue);
std::string ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, char const* defaultValue);
Strings ParseXmlAttribute(TinyXMLElement const& element, char const* attributeName, Strings const& defaultValue, char delimiter=',');