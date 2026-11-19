#include "XmlUtils.hpp"
#include "Engine/Core/XmlUtils.hpp"

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/IntVec3.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
int ParseXmlAttribute(XmlElement const& element, char const* attributeName, int defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}
	return atoi(attributeValue);
}

//-----------------------------------------------------------------------------------------------
char ParseXmlAttribute(XmlElement const& element, char const* attributeName, char defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	return attributeValue[0];
}

//-----------------------------------------------------------------------------------------------
bool ParseXmlAttribute(XmlElement const& element, char const* attributeName, bool defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	std::string value = attributeValue;
	if (value == "T" || value == "t" || value == "true" || value == "True")
	{
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
float ParseXmlAttribute(XmlElement const& element, char const* attributeName, float defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}
	return (float)atof(attributeValue);
}

//-----------------------------------------------------------------------------------------------
Rgba8 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Rgba8 const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	Rgba8 result = defaultValue;

	// SetFromText will either return attributeValue if true or defaultValue if false
	result.SetFromText(attributeValue);		
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec2 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Vec2 const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	Vec2 result = defaultValue;

	// SetFromText will either return attributeValue if true or defaultValue if false
	result.SetFromText(attributeValue);
	return result;
}

//-----------------------------------------------------------------------------------------------
IntVec2 ParseXmlAttribute(XmlElement const& element, char const* attributeName, IntVec2 const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	IntVec2 result = defaultValue;

	// SetFromText will either return attributeValue if true or defaultValue if false
	result.SetFromText(attributeValue);
	return result;
}

//-----------------------------------------------------------------------------------------------
IntVec3 ParseXmlAttribute(XmlElement const& element, char const* attributeName, IntVec3 const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	IntVec3 result = defaultValue;

	// SetFromText will either return attributeValue if true or defaultValue if false
	result.SetFromText(attributeValue);
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec3 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Vec3 const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	Vec3 result = defaultValue;

	result.SetFromText(attributeValue);
	return result;
}

//-----------------------------------------------------------------------------------------------
EulerAngles ParseXmlAttribute(XmlElement const& element, char const* attributeName, EulerAngles const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	EulerAngles result = defaultValue;

	result.SetFromText(attributeValue);
	return result;
}

//-----------------------------------------------------------------------------------------------
FloatRange ParseXmlAttribute(XmlElement const& element, char const* attributeName, FloatRange const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	FloatRange result = defaultValue;

	result.SetFromText(attributeValue);
	return result;
}

//-----------------------------------------------------------------------------------------------
std::string ParseXmlAttribute(XmlElement const& element, char const* attributeName, std::string const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	return attributeValue;
}

//-----------------------------------------------------------------------------------------------
std::string ParseXmlAttribute(XmlElement const& element, char const* attributeName, char const* defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}

	return attributeValue;
}

//-----------------------------------------------------------------------------------------------
Strings ParseXmlAttribute(XmlElement const& element, char const* attributeName, Strings const& defaultValues, char delimiter)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValues;
	}

	Strings result = SplitStringOnDelimiter(attributeValue, delimiter);
	return result;
}

unsigned short ParseXmlAttribute(XmlElement const& element, char const* attributeName, unsigned short const& defaultValue)
{
	char const* attributeValue = element.Attribute(attributeName);
	if (attributeValue == nullptr)
	{
		return defaultValue;
	}
	return (unsigned short int)atoi(attributeValue);
}
