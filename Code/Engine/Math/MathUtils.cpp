#include "Engine/Math/MathUtils.hpp"

#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <cmath>

//-----------------------------------------------------------------------------------------------
float ConvertDegreesToRadians(float degrees) 
{
	return degrees * (PI / 180.0f);
}

//-----------------------------------------------------------------------------------------------
float ConvertRadiansToDegrees(float radians) 
{
	return radians * (180.0f / PI);
}

//-----------------------------------------------------------------------------------------------
float CosDegrees(float degrees) 
{
	return cosf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float SinDegrees(float degrees) 
{
	return sinf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float TanDegrees(float degrees)
{
	return tanf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float Atan2Degrees(float y, float x) 
{
	return ConvertRadiansToDegrees(atan2f(y, x));
}

//-----------------------------------------------------------------------------------------------
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB) 
{
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return sqrtf(deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB) 
{
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return (deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB) 
{
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	float deltaZ = positionB.z - positionA.z;
	return sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB) 
{
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return sqrtf(deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB) 
{
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	float deltaZ = positionB.z - positionA.z;
	return (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB) 
{
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return (deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
int GetTaxicabDistance2D(IntVec2 const& pointA, IntVec2 const& pointB)
{
	int distanceX = pointB.x - pointA.x;
	int distanceY = pointB.y - pointA.y;
	return abs(distanceX) + abs(distanceY);
}

//-----------------------------------------------------------------------------------------------
float GetProjectedLength2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto)
{
	Vec2 vectorToNormalize = vectorToProjectOnto;
	Vec2 normalizedVectorToProjectInto = vectorToNormalize.GetNormalized();
	return DotProduct2D(vectorToProject, normalizedVectorToProjectInto);
}

//-----------------------------------------------------------------------------------------------
Vec2 GetProjectedVector2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto)
{
	Vec2 vectorToNormalize = vectorToProjectOnto;
	Vec2 normalizedVectorToProjectInto = vectorToNormalize.GetNormalized();
	float projectedLength = DotProduct2D(vectorToProject, normalizedVectorToProjectInto);
	return normalizedVectorToProjectInto * projectedLength;
}

//-----------------------------------------------------------------------------------------------
bool DoAABBsOverlap2D(AABB2 boxA, AABB2 boxB)
{
	bool overlapX = boxA.m_mins.x <= boxB.m_maxs.x && boxA.m_maxs.x >= boxB.m_mins.x;
	bool overlapY = boxA.m_mins.y <= boxB.m_maxs.y && boxA.m_maxs.y >= boxB.m_mins.y;
	return overlapX && overlapY;
}

//-----------------------------------------------------------------------------------------------
bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB) 
{
	float distanceSquared = GetDistanceSquared2D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB) 
{
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDisc2D(Vec2 const& point, Vec2 const& discCenter, float discRadius)
{
	float distanceSquared = GetDistanceSquared2D(point, discCenter);
	float radiusSquared = discRadius * discRadius;
	return distanceSquared < radiusSquared;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOrientedSector2D(Vec2 const& point, Vec2 const& sectorTip, float sectorFwdDegrees, float sectorApertureDegrees, float sectorRadius)
{
	if (!IsPointInsideDisc2D(point, sectorTip, sectorRadius))
	{
		return false;
	}

	Vec2 tipToPoint = point - sectorTip;
	float angularDisplacementDegrees = GetShortestAngularDispDegrees(tipToPoint.GetOrientationDegrees(), sectorFwdDegrees);

	if (fabsf(angularDisplacementDegrees) >= sectorApertureDegrees * 0.5f)
	{
		return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDirectedSector2D(Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorFwdNormal, float sectorApertureDegrees, float sectorRadius)
{
	if (!IsPointInsideDisc2D(point, sectorTip, sectorRadius))
	{
		return false;
	}

	float minDotProduct = cosf(ConvertDegreesToRadians(sectorApertureDegrees * 0.5f));
	Vec2 tipToPoint = point - sectorTip;
	float actualDotProduct = DotProduct2D(sectorFwdNormal, tipToPoint.GetNormalized());
	return actualDotProduct > minDotProduct;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideAABB2(Vec2 point, AABB2 const& alignedBox)
{
	return point.x >= alignedBox.m_mins.x
		&& point.x <= alignedBox.m_maxs.x
		&& point.y >= alignedBox.m_mins.y
		&& point.y <= alignedBox.m_maxs.y;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOBB2D(Vec2 point, OBB2 const& orientedBox)
{
	Vec2 direction = point - orientedBox.m_center;	

	Vec2 iBasis = orientedBox.m_iBasisNormal;
	Vec2 jBasis = iBasis.GetRotated90Degrees();

	float iBasisDistance = DotProduct2D(direction, iBasis);
	float jBasisDistance = DotProduct2D(direction, jBasis);

	if (iBasisDistance >= orientedBox.m_halfDimensions.x)
	{
		return false;
	}
	
	if (iBasisDistance <= -1.f * orientedBox.m_halfDimensions.x)
	{
		return false;
	}
	
	if (jBasisDistance >= orientedBox.m_halfDimensions.y)
	{
		return false;
	}
	
	if (jBasisDistance < -1.f * orientedBox.m_halfDimensions.y)
	{
		return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideCapsule2D(Vec2 point, Vec2 boneStart, Vec2 boneEnd, float radius)
{
	if (IsPointInsideDisc2D(point, boneStart, radius) || IsPointInsideDisc2D(point, boneEnd, radius))
	{
		return true;
	}
	// Check on the middle part 
	Vec2 nearestOnSegment = GetNearestPointOnLineSegment2D(point, boneStart, boneEnd);
	float pointToNearestSegmentLengthSquared = (point - nearestOnSegment).GetLengthSquared();
	float radiusSquared = radius * radius;

	if (pointToNearestSegmentLengthSquared <= radiusSquared)
	{
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideTriangle2D(Vec2 point, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2)
{
	Vec2 vecA = ccw0;
	Vec2 vecB = ccw1;
	Vec2 vecC = ccw2;

	// --- TEST I : A REGION ---
	Vec2 vecAB = vecB - vecA;
	Vec2 vecAP = point - vecA;
	Vec2 vecABPerpendicular = vecAB.GetRotatedMinus90Degrees();
	
	if (DotProduct2D(vecAP, vecABPerpendicular) > 0.f)
	{
		return false;
	}

	// --- TEST II : B REGION ---
	Vec2 vecBC = vecC - vecB;
	Vec2 vecBP = point - vecB;
	Vec2 vecBCPerpendicular = vecBC.GetRotatedMinus90Degrees();

	if (DotProduct2D(vecBP, vecBCPerpendicular) > 0.f)
	{
		return false;
	}

	// --- TEST III : C REGION ---
	Vec2 vecCA = vecA - vecC;
	Vec2 vecCP = point - vecC;
	Vec2 vecCAPerpendicular = vecCA.GetRotatedMinus90Degrees();

	if (DotProduct2D(vecCP, vecCAPerpendicular) > 0.f)
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideInfiniteLine2D(Vec2 referencePos, Vec2 pointOnLine, Vec2 anotherPointOnLine)
{
	float errorOffset = 0.0001f;
	Vec2 lineDirection = anotherPointOnLine - pointOnLine;

	if (lineDirection.GetLengthSquared() < errorOffset )
	{
		if ((referencePos - pointOnLine).GetLengthSquared() < errorOffset)
		{
			return true;
		}
	}

	Vec2 referenceDirection = referencePos - pointOnLine;
	Vec2 perpendicular = lineDirection.GetRotated90Degrees();
	Vec2 normalizedPerpendicular = perpendicular.GetNormalized();
	
	float lineDistance = fabsf(DotProduct2D(referenceDirection, normalizedPerpendicular));
	return lineDistance <= errorOffset;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideAABB3D(Vec3 const& point, AABB3 const& box)
{
	return point.x >= box.m_mins.x && point.x <= box.m_maxs.x
		&& point.y >= box.m_mins.y && point.y <= box.m_maxs.y
		&& point.z >= box.m_mins.z && point.z <= box.m_maxs.z;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideSphere3D(Vec3 const& point, Vec3 const& center, float radius)
{
	float distanceSquared = GetDistanceSquared3D(point, center);
	float radiusSquared = radius * radius;
	return distanceSquared < radiusSquared;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideZCylinder3D(Vec3 const& point, Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ)
{
	Vec2 pointXY(point.x, point.y);
	bool insideXY = IsPointInsideDisc2D(pointXY, cylinderCenterXY, cylinderRadius);
	bool insideZ = point.z >= cylinderMinMaxZ.m_min && point.z <= cylinderMinMaxZ.m_max;
	return insideXY && insideZ;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOBB3D(Vec3 const& point, OBB3 const& box)
{
	Vec3 localPos = box.GetLocalPosForWorldPos(point);

	if (localPos.x < -box.m_halfDimensions.x)	return false;
	if (localPos.x > box.m_halfDimensions.x)	return false;

	if (localPos.y < -box.m_halfDimensions.y)	return false;
	if (localPos.y > box.m_halfDimensions.y)	return false;

	if (localPos.z < -box.m_halfDimensions.z)	return false;
	if (localPos.z > box.m_halfDimensions.z)	return false;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsidePlane3D(Vec3 const& point, Plane3 plane)
{
	point, plane;
	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideLineSegment2D(Vec2 referencePos, Vec2 start, Vec2 end)
{
	float floatError = 0.00001f;
	
	Vec2 startToEnd = end - start;

	if (startToEnd.GetLength() < floatError)
	{
		return false;
	}

	Vec2 startToPos = referencePos - start;
	
	Vec2 projectedVector = GetProjectedVector2D(startToPos, startToEnd);
	float projectedLength = GetProjectedLength2D(startToPos, startToEnd);

	if (projectedLength < 0.0f || projectedLength > startToEnd.GetLength())
	{
		return false;
	}

	Vec2 projectedPoint = start + projectedVector;

	float perpendiclarDistanceSquared = (projectedPoint - referencePos).GetLengthSquared();
	return perpendiclarDistanceSquared < floatError;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius)
{
	if (IsPointInsideDisc2D(referencePos, discCenter, discRadius))
	{
		return referencePos;
	}

	Vec2 directionToMove = (referencePos - discCenter).GetNormalized();
	return discCenter + (directionToMove * discRadius);
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnAABB2D(Vec2 referencePos, AABB2 const& alignedBox)
{
	if (IsPointInsideAABB2(referencePos, alignedBox))
	{
		return referencePos;
	}
	float xClamped = GetClamped(referencePos.x, alignedBox.m_mins.x, alignedBox.m_maxs.x);
	float yClamped = GetClamped(referencePos.y, alignedBox.m_mins.y, alignedBox.m_maxs.y);
	
	return Vec2(xClamped, yClamped);
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnOBB2D(Vec2 referencePos, OBB2 const& orientedBox)
{
	Vec2 direction = referencePos - orientedBox.m_center;

	Vec2 iBasis = orientedBox.m_iBasisNormal;
	Vec2 jBasis = iBasis.GetRotated90Degrees();

	float iBasisDistance = DotProduct2D(direction, iBasis);
	float jBasisDistance = DotProduct2D(direction, jBasis);

	float clampedX = GetClamped(iBasisDistance, -orientedBox.m_halfDimensions.x, orientedBox.m_halfDimensions.x);
	float clampedY = GetClamped(jBasisDistance, -orientedBox.m_halfDimensions.y, orientedBox.m_halfDimensions.y);

	Vec2 nearestPoint = orientedBox.m_center + (iBasis * clampedX) + (jBasis * clampedY);
	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnInfiniteLine2D(Vec2 referencePos, Vec2 pointOnLine, Vec2 anotherPointOnLine)
{
	// Let pointOnLine be Start and anotherPointOnLine be End
	if (IsPointInsideInfiniteLine2D(referencePos, pointOnLine, anotherPointOnLine))
	{
		return referencePos;
	}

	Vec2 startToPos = referencePos - pointOnLine;
	Vec2 startToEnd = anotherPointOnLine - pointOnLine;
	Vec2 startToNormal = GetProjectedVector2D(startToPos, startToEnd);

	Vec2 nearestPoint = pointOnLine + startToNormal;
	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnLineSegment2D(Vec2 referencePos, Vec2 start, Vec2 end)
{
	Vec2 startToEnd = end - start;
	Vec2 startToPos = referencePos - start;
	Vec2 endToPos = referencePos - end;

	if (IsPointInsideLineSegment2D(referencePos, start, end))
	{
		return referencePos;
	}

	// --- VORONOI I : LEFT SIDE ----
	if (DotProduct2D(startToPos, startToEnd) < 0.f)
	{
		return start;
	}

	// --- VORONOI II : RIGHT SIDE ----
	if (DotProduct2D(endToPos, startToEnd) >= 0.f)
	{
		return end;
	}

	// --- VORONOI III : MIDDLE ----
	return GetNearestPointOnInfiniteLine2D(referencePos, start, end);
}

//----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnCapsule2D(Vec2 referencePos, Vec2 boneStart, Vec2 boneEnd, float radius)
{
	if (IsPointInsideCapsule2D(referencePos, boneStart, boneEnd, radius))
	{
		return referencePos;
	}

	Vec2 nearestCenterPointOnSegment = GetNearestPointOnLineSegment2D(referencePos, boneStart, boneEnd);
	Vec2 nearestSideOnLineSegment = (referencePos - nearestCenterPointOnSegment).GetNormalized();
	Vec2 nearestLineSegment = nearestCenterPointOnSegment + nearestSideOnLineSegment * radius;

	Vec2 nearestDiscStart = GetNearestPointOnDisc2D(referencePos, boneStart, radius);
	Vec2 nearestDiscEnd = GetNearestPointOnDisc2D(referencePos, boneEnd, radius);

	float distanceSegmentSquared = (referencePos - nearestLineSegment).GetLengthSquared();
	float distanceStartSquared = (referencePos - nearestDiscStart).GetLengthSquared();
	float distanceEndSquared = (referencePos - nearestDiscEnd).GetLengthSquared();

	// Check the distance between the bones and segment
	float minDistanceSquared = distanceSegmentSquared;
	Vec2 nearestPoint = nearestLineSegment;
	
	if (distanceStartSquared < minDistanceSquared)
	{
		minDistanceSquared = distanceStartSquared;
		nearestPoint = nearestDiscStart;
	}
	if (distanceEndSquared < minDistanceSquared)
	{
		nearestPoint = nearestDiscEnd;
	}

	return nearestPoint;
}

//---------------------------------------------------------------------------------------------- -
Vec2 GetNearestPointOnTriangle2D(Vec2 referencePos, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2)
{
	if (IsPointInsideTriangle2D(referencePos, ccw0, ccw1, ccw2))
	{
		return referencePos;
	}

	Vec2 posA = ccw0;
	Vec2 posB = ccw1;
	Vec2 posC = ccw2;

	Vec2 vecAB = posB - posA;
	Vec2 vecBC = posC - posB;
	Vec2 vecCA = posA - posC;

	// --- Voronoi I ---
	Vec2 vecAP = referencePos - posA;
	bool isBehindAB = DotProduct2D(vecAP, vecAB) < 0.f;
	bool isAfterCA = DotProduct2D(vecAP, vecCA) > 0.f;

	if (isBehindAB && isAfterCA)
	{
		return posA;
	}

	// --- Voronoi II ---
	Vec2 vecBP = referencePos - posB;
	bool isBehindBC = DotProduct2D(vecBP, vecBC) < 0.f;
	bool isAfterAB = DotProduct2D(vecBP, vecAB) > 0.f;
	
	if (isBehindBC && isAfterAB)
	{
		return posB;
	}

	// --- Voronoi III ---
	Vec2 vecCP = referencePos - posC;
	bool isBehindCA = DotProduct2D(vecCP, vecCA) < 0.f;
	bool isAfterBC = DotProduct2D(vecCP, vecBC) > 0.f;

	if (isBehindCA && isAfterBC)
	{
		return posC;
	}

	// --- Voronoi IV, V, VII ---
	Vec2 nearestLineSegmentAB = GetNearestPointOnLineSegment2D(referencePos, posA, posB);
	float distanceAB = (referencePos - nearestLineSegmentAB).GetLengthSquared();

	Vec2 nearestLineSegmentBC = GetNearestPointOnLineSegment2D(referencePos, posB, posC);
	float distanceBC = (referencePos - nearestLineSegmentBC).GetLengthSquared();

	Vec2 nearestLineSegmentCA = GetNearestPointOnLineSegment2D(referencePos, posC, posA);
	float distanceCA = (referencePos - nearestLineSegmentCA).GetLengthSquared();

	if (distanceAB < distanceBC && distanceAB < distanceCA)
	{
		return nearestLineSegmentAB;
	}
	if (distanceBC < distanceAB && distanceBC < distanceCA)
	{
		return nearestLineSegmentBC;
	}
	if (distanceCA < distanceAB && distanceCA < distanceBC)
	{
		return nearestLineSegmentCA;
	}

	return referencePos;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnAABB3D(Vec3 const& referencePos, AABB3 const& box)
{
	float nearestX = GetClamped(referencePos.x, box.m_mins.x, box.m_maxs.x);
	float nearestY = GetClamped(referencePos.y, box.m_mins.y, box.m_maxs.y);
	float nearestZ = GetClamped(referencePos.z, box.m_mins.z, box.m_maxs.z);
	return Vec3(nearestX, nearestY, nearestZ);
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnSphere3D(Vec3 const& referencePos, Vec3 const& center, float radius)
{
	if (IsPointInsideSphere3D(referencePos, center, radius))
	{
		return referencePos;
	}

	Vec3 direction = (referencePos - center).GetNormalized();
	return center + (direction * radius);
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnZCylinder3D(Vec3 const& referencePos, Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ)
{
	Vec2 referenceXY(referencePos.x, referencePos.y);
	Vec2 nearestXY = GetNearestPointOnDisc2D(referenceXY, cylinderCenterXY, cylinderRadius);
	float nearestZ = GetClamped(referencePos.z, cylinderMinMaxZ.m_min, cylinderMinMaxZ.m_max);

	return Vec3(nearestXY.x, nearestXY.y, nearestZ);
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnOBB3D(Vec3 const& referencePos, OBB3 const& box)
{
	Vec3 localPos = box.GetLocalPosForWorldPos(referencePos);

	float nearestLocalX = GetClamped(localPos.x, -box.m_halfDimensions.x, box.m_halfDimensions.x);
	float nearestLocalY = GetClamped(localPos.y, -box.m_halfDimensions.y, box.m_halfDimensions.y);
	float nearestLocalZ = GetClamped(localPos.z, -box.m_halfDimensions.z, box.m_halfDimensions.z);

	Vec3 nearestLocalPos(nearestLocalX, nearestLocalY, nearestLocalZ);
	return box.GetWorldPosForLocalPos(nearestLocalPos);
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedPoint2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint)
{
	if (!IsPointInsideDisc2D(fixedPoint, mobileDiscCenter, discRadius))
	{
		return false;
	}
	Vec2 directionToMove = (mobileDiscCenter - fixedPoint).GetNormalized();
	float overlapDistance = GetDistance2D(fixedPoint, mobileDiscCenter);
	float correction = discRadius - overlapDistance;

	mobileDiscCenter += directionToMove * correction;
	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius)
{
	if (!DoDiscsOverlap(mobileDiscCenter, discRadius, fixedDiscCenter, fixedDiscRadius))
	{
		return false;
	}

	Vec2 directionToMove = (mobileDiscCenter - fixedDiscCenter).GetNormalized();
	float overlapDepth = discRadius + fixedDiscRadius - GetDistance2D(mobileDiscCenter, fixedDiscCenter);

	mobileDiscCenter += directionToMove * overlapDepth;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscsOutOfEachOther2D(Vec2& aCenter, float aRadius, Vec2& bCenter, float bRadius)
{
	if (!DoDiscsOverlap(aCenter, aRadius, bCenter, bRadius))
	{
		return false;
	}
	Vec2 directionToMoveVecA = (aCenter - bCenter).GetNormalized();
	Vec2 directionToMoveVecB = (bCenter - aCenter).GetNormalized();
	float overlapDepth = (aRadius + bRadius - GetDistance2D(aCenter, bCenter)) / 2.0f;

	aCenter += directionToMoveVecA * overlapDepth;
	bCenter += directionToMoveVecB * overlapDepth;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedAABB2D(Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox)
{
	//Determine whether the disc is within the AABB2 Box before pushing disc out of fixed AABB2D
	float nearestX = GetClamped(mobileDiscCenter.x, fixedBox.m_mins.x, fixedBox.m_maxs.x);
	float nearestY = GetClamped(mobileDiscCenter.y, fixedBox.m_mins.y, fixedBox.m_maxs.y);

	float discToBoxX = mobileDiscCenter.x - nearestX;
	float discToBoxY = mobileDiscCenter.y - nearestY;

	float discToBoxLengthSquared = (discToBoxX * discToBoxX) + (discToBoxY * discToBoxY);
	
	if (discToBoxLengthSquared > (discRadius * discRadius))
	{
		return false;
	}

	Vec2 nearestPerimeter = Vec2(nearestX, nearestY);
	Vec2 directionToMove = (mobileDiscCenter - nearestPerimeter).GetNormalized();
	float overlapDistance = GetDistance2D(nearestPerimeter, mobileDiscCenter);
	float correction = discRadius - overlapDistance;

	mobileDiscCenter += directionToMove * correction;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DoAABBsOverlap3D(AABB3 const& boxA, AABB3 const& boxB)
{
	bool overlapX = boxA.m_mins.x <= boxB.m_maxs.x && boxA.m_maxs.x >= boxB.m_mins.x;
	bool overlapY = boxA.m_mins.y <= boxB.m_maxs.y && boxA.m_maxs.y >= boxB.m_mins.y;
	bool overlapZ = boxA.m_mins.z <= boxB.m_maxs.z && boxA.m_maxs.z >= boxB.m_mins.z;
	return overlapX && overlapY && overlapZ;
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap3D(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB)
{
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
}

//-----------------------------------------------------------------------------------------------
bool DoZCylindersOverlap3D(Vec2 cylinderACenterXY, float cylinderARadius, FloatRange cylinderAMinMaxZ, Vec2 cylinderBCenterXY, float cylinderBRadius, FloatRange cylinderBMinMaxZ)
{
	bool overlapXY = DoDiscsOverlap(cylinderACenterXY, cylinderARadius, cylinderBCenterXY, cylinderBRadius);
	bool overlapZ = cylinderAMinMaxZ.IsOverlappingWith(cylinderBMinMaxZ.m_min, cylinderBMinMaxZ.m_max);
	return overlapXY && overlapZ;
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndAABBOverlap3D(Vec3 sphereCenter, float sphereRadius, AABB3 box)
{
	Vec3 nearestPoint = GetNearestPointOnAABB3D(sphereCenter, box);
	float distanceSquared = GetDistanceSquared3D(sphereCenter, nearestPoint);
	return distanceSquared <= (sphereRadius * sphereRadius);
}

//-----------------------------------------------------------------------------------------------
bool DoZCylinderAndAABBOverlap3D(Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, AABB3 box)
{
	AABB2 boxXY(Vec2(box.m_mins.x, box.m_mins.y), Vec2(box.m_maxs.x, box.m_maxs.y));
	Vec2 nearestXY = GetNearestPointOnAABB2D(cylinderCenterXY, boxXY);

	float distSquaredXY = GetDistanceSquared2D(cylinderCenterXY, nearestXY);
	bool overlapXY = distSquaredXY <= (cylinderRadius * cylinderRadius);
	bool overlapZ = cylinderMinMaxZ.IsOverlappingWith(box.m_mins.z, box.m_maxs.z);

	return overlapXY && overlapZ;
}

//-----------------------------------------------------------------------------------------------
bool DoZCylinderAndSphereOverlap3D(Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, Vec3 sphereCenter, float sphereRadius)
{
	Vec3 nearestPoint = GetNearestPointOnZCylinder3D(sphereCenter, cylinderCenterXY, cylinderRadius, cylinderMinMaxZ);
	float distanceSquared = GetDistanceSquared3D(sphereCenter, nearestPoint);
	return distanceSquared <= (sphereRadius * sphereRadius);
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndOBBOverlap3D(Vec3 sphereCenter, float sphereRadius, OBB3 const& box)
{
	Vec3 nearestPoint = GetNearestPointOnOBB3D(sphereCenter, box);
	float distanceSquared = GetDistanceSquared3D(sphereCenter, nearestPoint);
	return distanceSquared <= sphereRadius * sphereRadius;
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndPlaneOverlap3D(Vec3 sphereCenter, float sphereRadius, Plane3 const& plane)
{
	Vec3 normal = plane.m_normal.GetNormalized();
	float signedAltitude = DotProduct3D(sphereCenter, normal) - plane.m_distanceFromOriginAlongNormal;

	return AbsValue(signedAltitude) <= sphereRadius;
}

//-----------------------------------------------------------------------------------------------
bool DoAABBAndPlaneOverlap3D(AABB3 const& box, Plane3 const& plane)
{
	Vec3 normal = plane.m_normal.GetNormalized();

	Vec3 corners[8];
	corners[0] = Vec3(box.m_mins.x, box.m_mins.y, box.m_mins.z);
	corners[1] = Vec3(box.m_mins.x, box.m_mins.y, box.m_maxs.z);
	corners[2] = Vec3(box.m_mins.x, box.m_maxs.y, box.m_mins.z);
	corners[3] = Vec3(box.m_mins.x, box.m_maxs.y, box.m_maxs.z);
	corners[4] = Vec3(box.m_maxs.x, box.m_mins.y, box.m_mins.z);
	corners[5] = Vec3(box.m_maxs.x, box.m_mins.y, box.m_maxs.z);
	corners[6] = Vec3(box.m_maxs.x, box.m_maxs.y, box.m_mins.z);
	corners[7] = Vec3(box.m_maxs.x, box.m_maxs.y, box.m_maxs.z);

	bool foundPointInFront = false;
	bool foundPointBehind = false;

	for (int cornerIndex = 0; cornerIndex < 8; cornerIndex++)
	{
		float signedAltitude = DotProduct3D(corners[cornerIndex], normal) - plane.m_distanceFromOriginAlongNormal;

		if (signedAltitude > 0.f)
		{
			foundPointInFront = true;
		}
		else if (signedAltitude < 0.f)
		{
			foundPointBehind = true;
		}
		else
		{
			return true;
		}
	}

	return foundPointInFront && foundPointBehind;
}

//-----------------------------------------------------------------------------------------------
bool DoOBBAndPlaneOverlap3D(OBB3 orientedBox, Plane3 const& plane)
{
	Vec3 normal = plane.m_normal.GetNormalized();

	Vec3 corners[8];
	orientedBox.DrawCornerPoints(corners);

	bool foundPointInFront = false;
	bool foundPointBehind = false;

	for (int cornerIndex = 0; cornerIndex < 8; cornerIndex++)
	{
		float signedAltitude = DotProduct3D(corners[cornerIndex], normal) - plane.m_distanceFromOriginAlongNormal;

		if (signedAltitude > 0.f)
		{
			foundPointInFront = true;
		}
		else if (signedAltitude < 0.f)
		{
			foundPointBehind = true;
		}
		else
		{
			return true;
		}
	}

	return foundPointInFront && foundPointBehind;
}

//-----------------------------------------------------------------------------------------------
void TransformPosition2D(Vec2& position, float uniformScale, float rotationDegrees, Vec2 const& translation)
{
	float rotationRadians = (PI / 180.f) * rotationDegrees;
	float dist = sqrtf(position.x * position.x + position.y * position.y);
	float thetaRadians = atan2f(position.y, position.x);

	dist *= uniformScale;
	thetaRadians += rotationRadians;
	position.x = translation.x + dist * cosf(thetaRadians);
	position.y = translation.y + dist * sinf(thetaRadians);
}

//-----------------------------------------------------------------------------------------------
void TransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation)
{
	float initialX = posToTransform.x;
	float initialY = posToTransform.y;

	posToTransform.x = (initialX * iBasis.x) + (initialY * jBasis.x) + translation.x;
	posToTransform.y = (initialX * iBasis.y) + (initialY * jBasis.y) + translation.y;
}

//-----------------------------------------------------------------------------------------------
void TransformPositionXY3D(Vec3& position, float uniformScale, float rotationDegreesAboutZ, Vec2 const& translationXY) 
{
	float rotationRadians = ConvertDegreesToRadians(rotationDegreesAboutZ);
	float distXY = sqrtf(position.x * position.x + position.y * position.y);
	float thetaRadians = atan2f(position.y, position.x);
	distXY *= uniformScale;
	thetaRadians += rotationRadians;
	position.x = translationXY.x + distXY * cosf(thetaRadians);
	position.y = translationXY.y + distXY * sinf(thetaRadians);
}

//-----------------------------------------------------------------------------------------------
void TransformPositionXY3D(Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation)
{
	float initialX = posToTransform.x;
	float initialY = posToTransform.y;
	
	posToTransform.x = (initialX * iBasis.x) + (initialY * jBasis.x) + translation.x;
	posToTransform.y = (initialX * iBasis.y) + (initialY * jBasis.y) + translation.y;
}

//-----------------------------------------------------------------------------------------------
Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec2 const& billboardScale)
{
	Vec3 targetForward = targetTransform.GetIBasis3D().GetNormalized();
	Vec3 targetLeft = targetTransform.GetJBasis3D().GetNormalized();
	Vec3 targetUp = targetTransform.GetKBasis3D().GetNormalized();
	Vec3 targetPosition = targetTransform.GetTranslation3D();

	Vec3 worldUp = Vec3(0.f, 0.f, 1.f);

	Vec3 iBasis = Vec3(1.f, 0.f, 0.f); // local +X: billboard normal
	Vec3 jBasis = Vec3(0.f, 1.f, 0.f); // local +Y: sprite horizontal
	Vec3 kBasis = Vec3(0.f, 0.f, 1.f); // local +Z: sprite vertical

	switch (billboardType)
	{
	case BillboardType::WORLD_UP_FACING:
	{
		iBasis = targetPosition - billboardPosition;
		iBasis.z = 0.f;

		if (iBasis.GetLengthSquared() < 0.0001f)
		{
			iBasis = -targetForward;
			iBasis.z = 0.f;
		}

		iBasis = iBasis.GetNormalized();
		kBasis = worldUp;
		jBasis = CrossProduct3D(kBasis, iBasis).GetNormalized();
		break;
	}

	case BillboardType::WORLD_UP_OPPOSING:
	{
		iBasis = -targetForward;
		iBasis.z = 0.f;

		if (iBasis.GetLengthSquared() < 0.0001f)
		{
			iBasis = Vec3(1.f, 0.f, 0.f);
		}

		iBasis = iBasis.GetNormalized();
		kBasis = worldUp;
		jBasis = CrossProduct3D(kBasis, iBasis).GetNormalized();
		break;
	}

	case BillboardType::FULL_FACING:
	{
		iBasis = targetPosition - billboardPosition;

		if (iBasis.GetLengthSquared() < 0.0001f)
		{
			iBasis = -targetForward;
		}

		iBasis = iBasis.GetNormalized();
		jBasis = CrossProduct3D(targetUp, iBasis).GetNormalized();
		kBasis = CrossProduct3D(iBasis, jBasis).GetNormalized();
		break;
	}

	case BillboardType::FULL_OPPOSING:
	{
		iBasis = -targetForward;
		jBasis = targetLeft;
		kBasis = targetUp;
		break;
	}

	case BillboardType::NONE:
	default:
		break;
	}

	iBasis *= billboardScale.x;
	jBasis *= billboardScale.y;

	Mat44 result;
	result.SetIJK3D(iBasis, jBasis, kBasis);
	result.SetTranslation3D(billboardPosition);
	return result;
}

//-----------------------------------------------------------------------------------------------
float GetClamped(float value, float minValue, float maxValue) 
{
	if (value < minValue) 
	{
		return minValue;
	}
	if (value > maxValue) 
	{
		return maxValue;
	}
	return value;
}

//-----------------------------------------------------------------------------------------------
int GetClamped(int value, int minValue, int maxValue)
{
	if (value < minValue)
	{
		return minValue;
	}
	if (value > maxValue)
	{
		return maxValue;
	}
	return value;
}

//-----------------------------------------------------------------------------------------------
float GetClampedZeroToOne(float value) 
{
	return GetClamped(value, 0.f, 1.f);
}

//-----------------------------------------------------------------------------------------------
float Interpolate(float start, float end, float fractionTowardEnd) 
{
	return start + (end - start) * fractionTowardEnd;
}

//-----------------------------------------------------------------------------------------------
float GetFractionWithinRange(float value, float rangeStart, float rangeEnd) 
{
	if (rangeStart == rangeEnd) {
		return 0.f;
	}
	return (value - rangeStart) / (rangeEnd - rangeStart);
}

//-----------------------------------------------------------------------------------------------
float RangeMap(float value, float inStart, float inEnd, float outStart, float outEnd) 
{
	float fraction = GetFractionWithinRange(value, inStart, inEnd);
	return Interpolate(outStart, outEnd, fraction);
}

//-----------------------------------------------------------------------------------------------
float RangeMapClamped(float value, float inStart, float inEnd, float outStart, float outEnd) 
{
	float fraction = GetFractionWithinRange(value, inStart, inEnd);
	fraction = GetClampedZeroToOne(fraction);
	return Interpolate(outStart, outEnd, fraction);
}

//-----------------------------------------------------------------------------------------------
int RoundDownToInt(float value) 
{
	return static_cast<int>(floorf(value));
}

//-----------------------------------------------------------------------------------------------
float DotProduct2D(Vec2 const& a, Vec2 const& b) {
	return a.x * b.x + a.y * b.y;
}

//-----------------------------------------------------------------------------------------------
float DotProduct3D(Vec3 const& a, Vec3 const& b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

//-----------------------------------------------------------------------------------------------
float DotProduct4D(Vec4 const& a, Vec4 const& b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

//-----------------------------------------------------------------------------------------------
float CrossProduct2D(Vec2 const& a, Vec2 const& b) 
{
	return a.x * b.y - a.y * b.x;
}

//-----------------------------------------------------------------------------------------------
Vec3 CrossProduct3D(Vec3 const& a, Vec3 const& b)
{
	float x = a.y * b.z - a.z * b.y;
	float y = a.z * b.x - a.x * b.z;
	float z = a.x * b.y - a.y * b.x;
	return Vec3(x, y, z);
}

//-----------------------------------------------------------------------------------------------
float GetShortestAngularDispDegrees(float startDegrees, float endDegrees) 
{
	float delta = fmodf(endDegrees - startDegrees, 360.f);
	if (delta > 180.f) {
		delta -= 360.f;
	}
	else if (delta < -180.f) {
		delta += 360.f;
	}
	return delta;
}

//-----------------------------------------------------------------------------------------------
float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees) 
{
	float delta = GetShortestAngularDispDegrees(currentDegrees, goalDegrees);
	if (fabsf(delta) <= maxDeltaDegrees) {
		return goalDegrees;
	}
	if (delta > 0.f) {
		return currentDegrees + maxDeltaDegrees;
	}

	return currentDegrees - maxDeltaDegrees;
}

//-----------------------------------------------------------------------------------------------
float GetAngleDegreesBetweenVectors2D(Vec2 const& a, Vec2 const& b)
{
	Vec2 normalizedA = a.GetNormalized();
	Vec2 normalizedB = b.GetNormalized();
	
	float vectorDotProduct = DotProduct2D(normalizedA, normalizedB);
	float radiansResult = acosf(vectorDotProduct / ((normalizedA.GetLength() * normalizedB.GetLength())));
	float degreesResult = ConvertRadiansToDegrees(radiansResult);
	
	return degreesResult;
}

//-----------------------------------------------------------------------------------------------
float GetAngleDegreesBetweenVectors3D(Vec3 const& a, Vec3 const& b)
{
	Vec3 normalizedA = a.GetNormalized();
	Vec3 normalizedB = b.GetNormalized();

	float vectorDotProduct = DotProduct3D(normalizedA, normalizedB);
	vectorDotProduct = GetClamped(vectorDotProduct, -1.f, 1.f);
	float radians = acosf(vectorDotProduct);
	float degreesResult = ConvertRadiansToDegrees(radians);
	return degreesResult;
}

//-----------------------------------------------------------------------------------------------
float NormalizeByte(unsigned char value)
{
	float result = RangeMapClamped(static_cast<float>(value), 0.f, 255.f, 0.f, 1.f);
	return result;
}

//-----------------------------------------------------------------------------------------------
unsigned char DenormalizeByte(float value)
{
	float clampedValue = GetClampedZeroToOne(value);
	int clampedResult = static_cast<int>(floorf(clampedValue * 256.f));
	if (clampedResult < 0)
	{
		clampedResult = 0;
	}
	if (clampedResult > 255)
	{
		clampedResult = 255;
	}

	unsigned char result = static_cast<unsigned char>(clampedResult);
	return result;
}

//-----------------------------------------------------------------------------------------------
float AbsValue(float a)
{
	return a > 0 ? a : -a;
}

//-----------------------------------------------------------------------------------------------
int AbsValue(int a)
{
	return a > 0 ? a : -a;
}

//-----------------------------------------------------------------------------------------------
double AbsValue(double a)
{
	return a > 0 ? a : -a;
}

//-----------------------------------------------------------------------------------------------
float GetMax(float a, float b)
{
	if (a > b)
	{
		return a;
	}
	return b;
}

//-----------------------------------------------------------------------------------------------
float GetMin(float a, float b)
{
	if (a < b)
	{
		return a;
	}
	return b;
}

//-----------------------------------------------------------------------------------------------
int GetMax(int a, int b)
{
	if (a > b)
	{
		return a;
	}
	return b;
}

//-----------------------------------------------------------------------------------------------
int GetMin(int a, int b)
{
	if (a < b)
	{
		return a;
	}
	return b;
}

//-----------------------------------------------------------------------------------------------
bool AreVectorsAlmostEqual(Vec3 compareA, Vec3 compareB)
{
	return AbsValue(compareA.x - compareB.x) < EPSILON
		&& AbsValue(compareA.y - compareB.y) < EPSILON
		&& AbsValue(compareA.z - compareB.z) < EPSILON;
}

//-----------------------------------------------------------------------------------------------
bool AreVectorsAlmostEqual(Vec2 compareA, Vec2 compareB)
{
	return AbsValue(compareA.x - compareB.x) < EPSILON
		&& AbsValue(compareA.y - compareB.y) < EPSILON;
}

//-----------------------------------------------------------------------------------------------
bool AreColorsEqual(Rgba8 compareA, Rgba8 compareB)
{
	return compareA.r == compareB.r
		&& compareA.g == compareB.g
		&& compareA.b == compareB.b
		&& compareA.a == compareB.a;
}
