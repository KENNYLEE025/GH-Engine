#include "Engine/Core/NamedStrings.hpp"

#include "Engine/Core/XmlUtils.hpp"

//-----------------------------------------------------------------------------------------------
void NamedStrings::PopulateFromXmlElementAttributes(XmlElement const& element)
{
	for (auto attribute = element.FirstAttribute(); attribute != nullptr; attribute = attribute->Next())
	{
		const char* attributeName = attribute->Name();
		m_keyValuePairs[attributeName] = attribute->Value();
	}
}

//-----------------------------------------------------------------------------------------------
void NamedStrings::SetValue(std::string const& keyName, std::string const& newValue)
{
	m_keyValuePairs[keyName] = newValue;
}

//-----------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue(std::string const& keyName, std::string const& defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	return found->second;
}

//-----------------------------------------------------------------------------------------------
bool NamedStrings::GetValue(std::string const& keyName, bool defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}
	std::string const& value = found->second;
	if (value == "true" || value == "True" || value == "T")
	{
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
int NamedStrings::GetValue(std::string const& keyName, int defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}
	std::string const& value = found->second;

	return atoi(value.c_str());
}

//-----------------------------------------------------------------------------------------------
float NamedStrings::GetValue(std::string const& keyName, float defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}
	std::string const& value = found->second;
	return static_cast<float>(atof(value.c_str()));
}

//-----------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue(std::string const& keyName, char const* defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}
	std::string const& value = found->second;
	return value;
}

//-----------------------------------------------------------------------------------------------
Rgba8 NamedStrings::GetValue(std::string const& keyName, Rgba8 const& defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	const char* value = found->second.c_str();
	Rgba8 result = defaultValue;
	result.SetFromText(value);
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec2 NamedStrings::GetValue(std::string const& keyName, Vec2 const& defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	const char* value = found->second.c_str();
	Vec2 result = defaultValue;
	result.SetFromText(value);
	return result;
}

//-----------------------------------------------------------------------------------------------
IntVec2 NamedStrings::GetValue(std::string const& keyName, IntVec2 const& defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	const char* value = found->second.c_str();
	IntVec2 result = defaultValue;
	result.SetFromText(value);
	return result;
}

//-----------------------------------------------------------------------------------------------
char NamedStrings::GetValue(std::string const& keyName, char const& defaultValue) const
{
	auto found = m_keyValuePairs.find(keyName);
	if (found == m_keyValuePairs.end())
	{
		return defaultValue;
	}
	
	char const* result = found->second.c_str();
	return result[0];
}

//-----------------------------------------------------------------------------------------------
bool NamedStrings::HasKey(std::string const& keyName) const
{
	return m_keyValuePairs.find(keyName) != m_keyValuePairs.end();
}
