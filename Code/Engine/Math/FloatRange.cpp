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
	return (floatMax > m_min && floatMin < m_max);
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::operator==(float const& compare) const
{
	return (m_min == compare && m_max == compare);
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::operator!=(float const& compare) const
{
	return (m_min != compare && m_max != compare);
}

//-----------------------------------------------------------------------------------------------
void FloatRange::operator=(float const& assignment)
{
	m_min = assignment;
	m_max = assignment;
}

//-----------------------------------------------------------------------------------------------
const FloatRange FloatRange::ZERO = FloatRange(0.f, 0.f);
const FloatRange FloatRange::ONE = FloatRange(1.f, 1.f);
const FloatRange FloatRange::ZERO_TO_ONE = FloatRange(0.f, 1.f);