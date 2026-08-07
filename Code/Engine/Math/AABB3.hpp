#pragma once

#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
struct AABB3
{
public:
	Vec3 m_mins;
	Vec3 m_maxs;

public:
	~AABB3() {};
	AABB3() {};
	AABB3(AABB3 const& copyFrom);
	explicit AABB3(float minX, float minY, float minZ, float maxX, float maxY, float maxZ);
	explicit AABB3(Vec3 const& mins, Vec3 const& maxs);

	Vec3 GetCenter() const;

public:
	static AABB3 const ORIGIN_BOX;
	static AABB3 const ZERO_TO_ONE;
};