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
	return intMax > m_min && intMin < m_max;
}

//-----------------------------------------------------------------------------------------------
void IntRange::operator=(int const& assignment)
{
	m_min = assignment;
	m_max = assignment;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::operator!=(int const& compare) const
{
	return m_min != compare && m_max != compare;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::operator==(int const& compare) const
{
	return m_min == compare && m_max == compare;
}

//-----------------------------------------------------------------------------------------------
const IntRange IntRange::ZERO = IntRange(0, 0);
const IntRange IntRange::ONE = IntRange(1, 1);
const IntRange IntRange::ZERO_TO_ONE = IntRange(0, 1);