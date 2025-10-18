#include "Engine/Math/FloatRange.hpp"

FloatRange::FloatRange()
{
	m_min = 0.f;
	m_max = 0.f;
}

FloatRange::FloatRange(float min, float max)
{
	m_min = min;
	m_max = max;
}

FloatRange::~FloatRange()
{

}
