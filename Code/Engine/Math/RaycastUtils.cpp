#include "Engine/Math/RaycastUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

#include <cmath>

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsDisc2D(Vec2 rayStart, Vec2 rayForwardNormal, float rayLength, Vec2 discCenter, float discRadius)
{
	RaycastResult2D result;

	Vec2 iNormalized = rayForwardNormal;
	Vec2 jNormalized = iNormalized.GetRotated90Degrees();
	Vec2 startToCenter = discCenter - rayStart;

	// Test I - If the start is inside the disc, return true
	if (IsPointInsideDisc2D(rayStart, discCenter, discRadius))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -rayForwardNormal;
		return result;
	}

	// Test II + III -- If the discs are at the left or right side of the ray (not colliding with the ray)
	float startToCenterJ = DotProduct2D(startToCenter, jNormalized);
	if (startToCenterJ >= discRadius)
	{
		return result;
	}
	if (startToCenterJ <= -discRadius)
	{
		return result;
	}

	// Test IV + V -- If the discs are after the end of the ray or before the start of the ray
	float startToCenterI = DotProduct2D(startToCenter, iNormalized);
	if (startToCenterI >= rayLength + discRadius)
	{
		return result;
	}
	if (startToCenterI <= -discRadius)
	{
		return result;
	}

	// Test VI -- If the ray's impact distance is greater than the length or less than zero
	float adjustmentDistance = sqrt((discRadius * discRadius) - (startToCenterJ * startToCenterJ));
	float impactDistance = startToCenterI - adjustmentDistance;

	if (impactDistance >= rayLength)
	{
		return result;
	}

	if (impactDistance <= 0.f)
	{
		return result;
	}

	// Test VII -- Raycast success
	result.m_didImpact = true;
	result.m_impactDist = impactDistance;
	result.m_impactPos = rayStart + (rayForwardNormal * result.m_impactDist);
	result.m_impactNormal = (result.m_impactPos - discCenter).GetNormalized();
	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsAABB2D(Vec2 rayStart, Vec2 rayForwardNormal, float rayLength, AABB2 box)
{
	RaycastResult2D result;

	// Is point inside box from the end of the ray
	if (IsPointInsideAABB2(rayStart, box))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -rayForwardNormal;
		return result;
	}


	// If AABB2 does not overlap, return result
	Vec2 rayEnd = rayStart + (rayForwardNormal * rayLength);
	AABB2 rayBounds;
	rayBounds.m_mins = Vec2(GetMin(rayStart.x, rayEnd.x), GetMin(rayStart.y, rayEnd.y));
	rayBounds.m_maxs = Vec2(GetMax(rayStart.x, rayEnd.x), GetMax(rayStart.y, rayEnd.y));

	FloatRange boxRangeX = FloatRange(box.m_mins.x, box.m_maxs.x);
	FloatRange boxRangeY = FloatRange(box.m_mins.y, box.m_maxs.y);
	if (!boxRangeX.IsOverlappingWith(rayBounds.m_mins.x, rayBounds.m_maxs.x) || !boxRangeY.IsOverlappingWith(rayBounds.m_mins.y, rayBounds.m_maxs.y))
	{
		return result;
	}

	float rayLengthX = rayEnd.x - rayStart.x;
	float rayLengthY = rayEnd.y - rayStart.y;

	// Use time
	float minTx = 0.f;
	float maxTx = 1.f;
	float minTy = 0.f;
	float maxTy = 1.f;

	// X slab times
	if (rayLengthX == 0.f)
	{
		// Ray parallel to Y axis: must already be within X range to ever hit
		if (rayStart.x < box.m_mins.x || rayStart.x > box.m_maxs.x)
		{
			return result;
		}
	}
	else
	{
		minTx = (box.m_mins.x - rayStart.x) / rayLengthX;
		maxTx = (box.m_maxs.x - rayStart.x) / rayLengthX;
		if (minTx > maxTx)
		{
			float t = minTx;
			minTx = maxTx;
			maxTx = t;
		}
	}

	// Y slab times
	if (rayLengthY == 0.f)
	{
		if (rayStart.y < box.m_mins.y || rayStart.y > box.m_maxs.y)
		{
			return result;
		}
	}
	else
	{
		minTy = (box.m_mins.y - rayStart.y) / rayLengthY;
		maxTy = (box.m_maxs.y - rayStart.y) / rayLengthY;
		if (minTy > maxTy)
		{
			float t = minTy;
			minTy = maxTy;
			maxTy = t;
		}
	}

	FloatRange rangeX(minTx, maxTx);
	FloatRange rangeY(minTy, maxTy);

	if (rangeX.IsOverlappingWith(rangeY.m_min, rangeY.m_max))
	{
		float tEnter = GetMax(rangeX.m_min, rangeY.m_min);
		float tExit = GetMin(rangeX.m_max, rangeY.m_max);

		// segment is [0,1]
		if (tExit < 0.f || tEnter > 1.f)
		{
			return result;
		}

		float hitScale = tEnter;
		result.m_didImpact = true;
		result.m_impactDist = rayLength * hitScale;
		result.m_impactPos = rayStart + (rayForwardNormal * result.m_impactDist);

		if (rangeX.m_min > rangeY.m_min)
		{
			// entered through X slab
			result.m_impactNormal = (rayLengthX > 0.f) ? Vec2(-1.f, 0.f) : Vec2(1.f, 0.f);
		}
		else
		{
			// entered through Y slab
			result.m_impactNormal = (rayLengthY > 0.f) ? Vec2(0.f, -1.f) : Vec2(0.f, 1.f);
		}

		return result;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsLineSegment2D(Vec2 rayStart, Vec2 rayForwardNormal, float rayLength, Vec2 lineStart, Vec2 lineEnd)
{
	Vec2 i = rayForwardNormal.GetNormalized();	// Forward
	Vec2 j = i.GetRotated90Degrees();			// Left

	RaycastResult2D result;

	Vec2 rayLineLength = rayStart + (rayForwardNormal * rayLength);
	Vec2 rayToSegmentA = lineStart - rayStart;
	Vec2 rayToSegmentB = lineEnd - rayStart;

	float rayToSegmentA_j = DotProduct2D(rayToSegmentA, j);
	float rayToSegmentB_j = DotProduct2D(rayToSegmentB, j);

	// If the line segment is to the left or right - Miss
	if (rayToSegmentA_j * rayToSegmentB_j >= 0.f)
	{
		return result;
	}

	float rayToSegmentA_i = DotProduct2D(rayToSegmentA, i);
	float rayToSegmentB_i = DotProduct2D(rayToSegmentB, i);

	// Too late
	if (rayToSegmentA_i <= 0.f && rayToSegmentB_i <= 0.f)
	{
		return result;
	}

	// Too early
	if (rayToSegmentA_i >= rayLength && rayToSegmentB_i >= rayLength)
	{
		return result;
	}

	float lineSegmentHitFraction = rayToSegmentA_j / (rayToSegmentA_j - rayToSegmentB_j);
	float impactDistance = rayToSegmentA_i + (lineSegmentHitFraction * (rayToSegmentB_i - rayToSegmentA_i));

	// Crossing too early or too late
	if (impactDistance < 0.f || impactDistance > rayLength)
	{
		return result;
	}

	Vec2 impactPosition = rayStart + (i * impactDistance);
	Vec2 impactNormal = (lineEnd - lineStart).GetNormalized().GetRotated90Degrees();
	if (DotProduct2D(impactNormal, i) > 0.f)
	{
		impactNormal *= -1.f;
	}

	result.m_didImpact = true;
	result.m_impactDist = impactDistance;
	result.m_impactPos = impactPosition;
	result.m_impactNormal = impactNormal;
	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsSphere3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, Vec3 sphereCenter, float sphereRadius)
{
	RaycastResult3D result;

	Vec3 iNormalized = rayForwardNormal.GetNormalized();
	Vec3 startToCenter = sphereCenter - rayStart;

	// Test I -- If the start is inside the sphere, return true
	if (IsPointInsideSphere3D(rayStart, sphereCenter, sphereRadius))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -iNormalized;
		return result;
	}

	// Test II -- If the sphere is behind the ray start or too far beyond the ray end
	float startToCenterI = DotProduct3D(startToCenter, iNormalized);
	if (startToCenterI < 0.f || startToCenterI > rayLength + sphereRadius)
	{
		return result;
	}

	// Test III -- If the perpendicular distance from sphere center to ray is greater than radius
	float startToCenterLengthSquared = DotProduct3D(startToCenter, startToCenter);
	float perpendicularDistanceSquared = startToCenterLengthSquared - (startToCenterI * startToCenterI);
	float sphereRadiusSquared = sphereRadius * sphereRadius;

	if (perpendicularDistanceSquared > sphereRadiusSquared)
	{
		return result;
	}

	// Test IV -- Compute impact distance
	float distanceToImpact = sqrtf(sphereRadiusSquared - perpendicularDistanceSquared);
	float impactDistance = startToCenterI - distanceToImpact;

	if (impactDistance < 0.f || impactDistance > rayLength)
	{
		return result;
	}

	// Test V -- Raycast success
	result.m_didImpact = true;
	result.m_impactDist = impactDistance;
	result.m_impactPos = rayStart + (iNormalized * result.m_impactDist);
	result.m_impactNormal = (result.m_impactPos - sphereCenter).GetNormalized();
	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsAABB3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, AABB3 box)
{
	RaycastResult3D result;

	Vec3 iNormalized = rayForwardNormal.GetNormalized();
	Vec3 rayEnd = rayStart + (iNormalized * rayLength);
	Vec3 rayDisplacement = rayEnd - rayStart;

	// Test I -- If the start is inside the box, return true
	if (IsPointInsideAABB3D(rayStart, box))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -iNormalized;
		return result;
	}

	// Use time
	float tEnter = 0.f;
	float tExit = 1.f;
	Vec3 impactNormal;

	// Test II -- X slab
	if (rayDisplacement.x == 0.f)
	{
		if (rayStart.x < box.m_mins.x || rayStart.x > box.m_maxs.x)
		{
			return result;
		}
	}
	else
	{
		float tMinX = (box.m_mins.x - rayStart.x) / rayDisplacement.x;
		float tMaxX = (box.m_maxs.x - rayStart.x) / rayDisplacement.x;
		float tEnterX = GetMin(tMinX, tMaxX);
		float tExitX = GetMax(tMinX, tMaxX);

		if (tEnterX > tEnter)
		{
			tEnter = tEnterX;
			impactNormal = (tMinX < tMaxX) ? Vec3(-1.f, 0.f, 0.f) : Vec3(1.f, 0.f, 0.f);
		}

		tExit = GetMin(tExit, tExitX);
		if (tEnter > tExit)
		{
			return result;
		}
	}

	// Test III -- Y slab
	if (rayDisplacement.y == 0.f)
	{
		if (rayStart.y < box.m_mins.y || rayStart.y > box.m_maxs.y)
		{
			return result;
		}
	}
	else
	{
		float tMinY = (box.m_mins.y - rayStart.y) / rayDisplacement.y;
		float tMaxY = (box.m_maxs.y - rayStart.y) / rayDisplacement.y;
		float tEnterY = GetMin(tMinY, tMaxY);
		float tExitY = GetMax(tMinY, tMaxY);

		if (tEnterY > tEnter)
		{
			tEnter = tEnterY;
			impactNormal = (tMinY < tMaxY) ? Vec3(0.f, -1.f, 0.f) : Vec3(0.f, 1.f, 0.f);
		}

		tExit = GetMin(tExit, tExitY);
		if (tEnter > tExit)
		{
			return result;
		}
	}

	// Test IV -- Z slab
	if (rayDisplacement.z == 0.f)
	{
		if (rayStart.z < box.m_mins.z || rayStart.z > box.m_maxs.z)
		{
			return result;
		}
	}
	else
	{
		float tMinZ = (box.m_mins.z - rayStart.z) / rayDisplacement.z;
		float tMaxZ = (box.m_maxs.z - rayStart.z) / rayDisplacement.z;
		float tEnterZ = GetMin(tMinZ, tMaxZ);
		float tExitZ = GetMax(tMinZ, tMaxZ);

		if (tEnterZ > tEnter)
		{
			tEnter = tEnterZ;
			impactNormal = (tMinZ < tMaxZ) ? Vec3(0.f, 0.f, -1.f) : Vec3(0.f, 0.f, 1.f);
		}

		tExit = GetMin(tExit, tExitZ);
		if (tEnter > tExit)
		{
			return result;
		}
	}

	// Test V -- If the impact time is outside the ray segment, return miss
	if (tEnter < 0.f || tEnter > 1.f)
	{
		return result;
	}

	// Test VI -- Raycast success
	result.m_didImpact = true;
	result.m_impactDist = tEnter * rayLength;
	result.m_impactPos = rayStart + (iNormalized * result.m_impactDist);
	result.m_impactNormal = impactNormal;
	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsZCylinder3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ)
{
	RaycastResult3D result;

	Vec3 iNormalized = rayForwardNormal.GetNormalized();
	Vec3 rayEnd = rayStart + (iNormalized * rayLength);

	// Test I -- If the start is inside the cylinder, return true
	if (IsPointInsideZCylinder3D(rayStart, cylinderCenterXY, cylinderRadius, cylinderMinMaxZ))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -iNormalized;
		return result;
	}

	bool foundImpact = false;
	float nearestImpactDistance = rayLength;
	Vec3 nearestImpactPosition = rayEnd;
	Vec3 nearestImpactNormal = iNormalized;

	Vec2 rayStartXY(rayStart.x, rayStart.y);
	Vec2 rayForwardNormalXY(iNormalized.x, iNormalized.y);

	// Test II - Raycast vs Side of Cylinder
	float rayLengthXY = rayForwardNormalXY.GetLength() * rayLength;
	if (rayLength > 0.f)
	{
		rayForwardNormalXY.Normalize();

		RaycastResult2D resultXY = RaycastVsDisc2D(rayStartXY, rayForwardNormalXY, rayLengthXY, cylinderCenterXY, cylinderRadius);
		if (resultXY.m_didImpact)
		{
			float impactFraction = resultXY.m_impactDist / rayLengthXY;
			float impactDistance = impactFraction * rayLength;
			Vec3 impactPosition = rayStart + (iNormalized * impactDistance);

			if (impactPosition.z >= cylinderMinMaxZ.m_min && impactPosition.z <= cylinderMinMaxZ.m_max)
			{
				foundImpact = true;
				nearestImpactDistance = impactDistance;
				nearestImpactPosition = impactPosition;
				nearestImpactNormal = Vec3(resultXY.m_impactNormal.x, resultXY.m_impactNormal.y, 0.f);
			}
		}
	}

	// Test III - Raycast vs Top Disc
	if (iNormalized.z < 0.f)
	{
		float impactFraction = (cylinderMinMaxZ.m_max - rayStart.z) / (rayEnd.z - rayStart.z);
		if (impactFraction >= 0.f && impactFraction <= 1.f)
		{
			float impactDist = impactFraction * rayLength;
			if (impactDist <= nearestImpactDistance)
			{
				Vec3 impactPos = rayStart + (iNormalized * impactDist);
				Vec2 impactPosXY(impactPos.x, impactPos.y);

				if (GetDistanceSquared2D(impactPosXY, cylinderCenterXY) <= (cylinderRadius * cylinderRadius))
				{
					foundImpact = true;
					nearestImpactDistance = impactDist;
					nearestImpactPosition = impactPos;
					nearestImpactNormal = Vec3(0.f, 0.f, 1.f);
				}
			}
		}
	}

	// Test IV -- Bottom cap hit
	if (iNormalized.z > 0.f)
	{
		float impactFraction = (cylinderMinMaxZ.m_min - rayStart.z) / (rayEnd.z - rayStart.z);
		if (impactFraction >= 0.f && impactFraction <= 1.f)
		{
			float impactDist = impactFraction * rayLength;
			if (impactDist <= nearestImpactDistance)
			{
				Vec3 impactPos = rayStart + (iNormalized * impactDist);
				Vec2 impactPosXY(impactPos.x, impactPos.y);

				if (GetDistanceSquared2D(impactPosXY, cylinderCenterXY) <= (cylinderRadius * cylinderRadius))
				{
					foundImpact = true;
					nearestImpactDistance = impactDist;
					nearestImpactPosition = impactPos;
					nearestImpactNormal = Vec3(0.f, 0.f, -1.f);
				}
			}
		}
	}

	// Test V -- Finalize result
	if (foundImpact)
	{
		result.m_didImpact = true;
		result.m_impactDist = nearestImpactDistance;
		result.m_impactPos = nearestImpactPosition;
		result.m_impactNormal = nearestImpactNormal;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsOBB3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, OBB3 const& box)
{
	RaycastResult3D result;

	Vec3 localRayStart = box.GetLocalPosForWorldPos(rayStart);

	Vec3 rayEnd = rayStart + (rayForwardNormal * rayLength);
	Vec3 localRayEnd = box.GetLocalPosForWorldPos(rayEnd);
	Vec3 localRayForward = (localRayEnd - localRayStart).GetNormalized();

	AABB3 localAABB(-box.m_halfDimensions, box.m_halfDimensions);

	RaycastResult3D localResult = RaycastVsAABB3D(localRayStart, localRayForward, rayLength, localAABB);

	if (!localResult.m_didImpact)
	{
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = localResult.m_impactDist;
	result.m_impactPos = box.GetWorldPosForLocalPos(localResult.m_impactPos);

	Vec3 localNormal = localResult.m_impactNormal;

	result.m_impactNormal = Vec3::ZERO;
	result.m_impactNormal += box.m_iBasisNormal * localNormal.x;
	result.m_impactNormal += box.m_jBasisNormal * localNormal.y;
	result.m_impactNormal += box.m_kBasisNormal * localNormal.z;
	result.m_impactNormal = result.m_impactNormal.GetNormalized();

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsPlane3D(Vec3 rayStart, Vec3 rayForwardNormal, float rayLength, Plane3 const& plane)
{
	RaycastResult3D result;

	float rayStartAltitude = DotProduct3D(rayStart, plane.m_normal) - plane.m_distanceFromOriginAlongNormal;
	float rayForwardAltitudeDelta = DotProduct3D(rayForwardNormal, plane.m_normal);

	// Ray is parallel to the plane.
	if (rayForwardAltitudeDelta == 0.f)
	{
		return result;
	}

	float impactDist = -rayStartAltitude / rayForwardAltitudeDelta;

	if (impactDist < 0.f)
	{
		return result;
	}

	if (impactDist > rayLength)
	{
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = impactDist;
	result.m_impactPos = rayStart + (rayForwardNormal * impactDist);

	// Normal should oppose the ray direction for cleaner impact visualization.
	if (rayForwardAltitudeDelta < 0.f)
	{
		result.m_impactNormal = plane.m_normal;
	}
	else
	{
		result.m_impactNormal = -plane.m_normal;
	}

	return result;
}