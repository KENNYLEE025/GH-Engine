#include "Engine/Math/AABB3.hpp"

//-----------------------------------------------------------------------------------------------
AABB3::AABB3(AABB3 const& copyFrom)
{
	m_mins = copyFrom.m_mins;
	m_maxs = copyFrom.m_maxs;
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3(float minX, float minY, float minZ, float maxX, float maxY, float maxZ)
{
	m_mins = Vec3(minX, minY, minZ);
	m_maxs = Vec3(maxX, maxY, maxZ);
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3(Vec3 const& mins, Vec3 const& maxs)
{
	m_mins = mins;
	m_maxs = maxs;
}

//-----------------------------------------------------------------------------------------------
Vec3 AABB3::GetCenter() const
{
	return Vec3((m_mins.x + m_maxs.x) * 0.5f, (m_mins.y + m_maxs.y) * 0.5f, (m_mins.z + m_maxs.z) * 0.5f);

}

//-----------------------------------------------------------------------------------------------
AABB3 const AABB3::ORIGIN_BOX	= AABB3(Vec3(-0.5f, -0.5f, -0.5f), Vec3(0.5f, 0.5f, 0.5f));
AABB3 const AABB3::ZERO_TO_ONE	= AABB3(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));