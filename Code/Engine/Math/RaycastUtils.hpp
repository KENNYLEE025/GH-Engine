#pragma once

#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/FloatRange.hpp"

struct AABB2;
struct AABB3;
struct OBB3;
struct Plane3;


//-----------------------------------------------------------------------------------------------
struct RaycastResult2D
{
	bool m_didImpact = false;
	float m_impactDist = 0.f;
	Vec2 m_impactPos;
	Vec2 m_impactNormal;
};

//-----------------------------------------------------------------------------------------------
struct RaycastResult3D
{
	bool m_didImpact = false;
	float m_impactDist = 0.f;
	Vec3 m_impactPos;
	Vec3 m_impactNormal;
};

//-----------------------------------------------------------------------------------------------
// 2D Raycasting
RaycastResult2D RaycastVsDisc2D(Vec2 rayStart, Vec2 rayForwardNormal, float rayLength, Vec2 discCenter, float discRadius);
RaycastResult2D RaycastVsAABB2D(Vec2 rayStart, Vec2 rayForwardNormal, float rayLength, AABB2 box);
RaycastResult2D RaycastVsLineSegment2D(Vec2 rayStart, Vec2 rayForwardNormal, float rayLength, Vec2 lineStart, Vec2 lineEnd);

//-----------------------------------------------------------------------------------------------
// 3D Raycasting
RaycastResult3D RaycastVsSphere3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, Vec3 sphereCenter, float sphereRadius);
RaycastResult3D RaycastVsAABB3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, AABB3 box);
RaycastResult3D RaycastVsZCylinder3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ);
RaycastResult3D RaycastVsOBB3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, OBB3 const& box);
RaycastResult3D RaycastVsPlane3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, Plane3 const& plane);