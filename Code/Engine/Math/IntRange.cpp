#include "Engine/Math/IntRange.hpp"

//-----------------------------------------------------------------------------------------------
IntRange::IntRange()
{
	m_min = 0;
	m_max = 0;
}

//-----------------------------------------------------------------------------------------------
IntRange::IntRange(int min, int max)
{
	m_min = min;
	m_max = max;
}

//-----------------------------------------------------------------------------------------------
IntRange::~IntRange()
{

}

//-----------------------------------------------------------------------------------------------
bool IntRange::IsOnRange(int number)
{
	return number >= m_min && number <= m_max;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::IsOverlappingWith(int intMin, int intMax)
{
	return ((intMin >= m_min && intMin < m_max) && (intMax > m_min && intMax <= m_max) && (intMax > intMin));
}