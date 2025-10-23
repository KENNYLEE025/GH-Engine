#include "Engine/Math/FloatRange.hpp"

//-----------------------------------------------------------------------------------------------
FloatRange::FloatRange()
{
	m_min = 0.f;
	m_max = 0.f;
}

//-----------------------------------------------------------------------------------------------
FloatRange::FloatRange(float min, float max)
{
	m_min = min;
	m_max = max;
}

//-----------------------------------------------------------------------------------------------
FloatRange::~FloatRange()
{

}

//-----------------------------------------------------------------------------------------------
bool FloatRange::IsOnRange(float number)
{
	return (m_min <= number || m_max >= number);
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::IsOverlappingWith(float floatMin, float floatMax)
{
	return ((floatMin >= m_min && floatMin < m_max) && (floatMax > m_min && floatMax <= m_max) && (floatMax > floatMin));
}

