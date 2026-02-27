#include "Engine/Math/AABB2.hpp"

//-----------------------------------------------------------------------------------------------
AABB2::AABB2(AABB2 const& copyFrom)
	: m_mins(copyFrom.m_mins)
	, m_maxs(copyFrom.m_maxs)
{
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2(float minX, float minY, float maxX, float maxY)
	: m_mins(Vec2(minX, minY))
	, m_maxs(Vec2(maxX, maxY))
{
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2(const Vec2& mins, const Vec2& maxs)
	: m_mins(mins)
	, m_maxs(maxs)
{
}

//-----------------------------------------------------------------------------------------------
bool AABB2::IsPointInside(const Vec2& point) const
{
	if (point.x < m_mins.x || point.x > m_maxs.x || point.y < m_mins.y || point.y > m_maxs.y)
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetCenter() const
{
	return Vec2((m_mins.x + m_maxs.x) * 0.5f, (m_mins.y + m_maxs.y) * 0.5f);
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetDimensions() const 
{
	return Vec2(m_maxs.x - m_mins.x, m_maxs.y - m_mins.y);
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetNearestPoint(Vec2 const& referencePosition) const
{
	Vec2 nearestPoint = referencePosition;
	if (referencePosition.x < m_mins.x)
	{
		nearestPoint.x = m_mins.x;
	}	
	else if (referencePosition.x > m_maxs.x)
	{
		nearestPoint.x = m_maxs.x;
	}

	if (referencePosition.y < m_mins.y)
	{
		nearestPoint.y = m_mins.y;
	}
	else if (referencePosition.y > m_maxs.y)
	{
		nearestPoint.y = m_maxs.y;
	}

	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetPointAtUV(Vec2 const& uv) const
{
	return Vec2(m_mins.x + uv.x * (m_maxs.x - m_mins.x), m_mins.y + uv.y * (m_maxs.y - m_mins.y));
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetUVForPoint(Vec2 const& point) const
{
	return Vec2((point.x - m_mins.x) / (m_maxs.x - m_mins.x), (point.y - m_mins.y) / (m_maxs.y - m_mins.y));
}

//-----------------------------------------------------------------------------------------------
void AABB2::Translate(Vec2 const& translatonToApply)
{
	m_mins = m_mins + translatonToApply;
	m_maxs = m_maxs + translatonToApply;
}

//-----------------------------------------------------------------------------------------------
void AABB2::SetCenter(Vec2 const& newCenter)
{
	Vec2 halfDimensions = GetDimensions() * 0.5f;
	m_mins = newCenter - halfDimensions;
	m_maxs = newCenter + halfDimensions;
}

//-----------------------------------------------------------------------------------------------
void AABB2::SetDimensions(Vec2 const& newDimensions)
{
	Vec2 center = GetCenter();
	Vec2 halfDimensions = newDimensions * 0.5f;
	m_mins = center - halfDimensions;
	m_maxs = center + halfDimensions;
}

//-----------------------------------------------------------------------------------------------
void AABB2::StretchToIncludePoint(Vec2 const& point)
{
	if (point.x < m_mins.x)
	{
		m_mins.x = point.x;
	}
	else if (point.x > m_maxs.x)
	{
		m_maxs.x = point.x;
	}
	if (point.y < m_mins.y)
	{
		m_mins.y = point.y;
	}
	else if (point.y > m_maxs.y)
	{
		m_maxs.y = point.y;
	}
}

//-----------------------------------------------------------------------------------------------
const AABB2 AABB2::ZERO_TO_ONE = AABB2(Vec2(0.f, 0.f), Vec2(1.f, 1.f));