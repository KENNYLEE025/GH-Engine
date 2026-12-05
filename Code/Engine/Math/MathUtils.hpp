#pragma once

#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Rgba8.hpp"

// -----------------------------------------------------------------------------------------------
class	FloatRange;
struct	IntVec2;
struct	AABB2;
struct	AABB3;
struct	OBB2;
struct	OBB3;
struct	Plane3;

//-----------------------------------------------------------------------------------------------
constexpr float PI = 3.14159265358979323846f;
constexpr float EPSILON = 0.00001f;

//-----------------------------------------------------------------------------------------------
enum class BillboardType
{
	NONE = -1,
	WORLD_UP_FACING,
	WORLD_UP_OPPOSING,
	FULL_FACING,
	FULL_OPPOSING,
	COUNT
};

//-----------------------------------------------------------------------------------------------
// Clamp and Linear Interpolation (Lerp) Utilities
float	GetClamped(float value, float minValue, float maxValue);
int		GetClamped(int value, int minValue, int maxValue);
float	GetClampedZeroToOne(float value);
float	Interpolate(float start, float end, float fractionTowardEnd);
float	GetFractionWithinRange(float value, float rangeStart, float rangeEnd);
float	RangeMap(float value, float inStart, float inEnd, float outStart, float outEnd);
float	RangeMapClamped(float value, float inStart, float inEnd, float outStart, float outEnd);
int		RoundDownToInt(float value);

//-----------------------------------------------------------------------------------------------
// Dot and Cross Product Utilities
float	DotProduct2D(Vec2 const& a, Vec2 const& b);
float	DotProduct3D(Vec3 const& a, Vec3 const& b);
float	DotProduct4D(Vec4 const& a, Vec4 const& b);
float	CrossProduct2D(Vec2 const& a, Vec2 const& b);
Vec3	CrossProduct3D(Vec3 const& a, Vec3 const& b);

//-----------------------------------------------------------------------------------------------
// Angle Utilities
float	ConvertDegreesToRadians(float degrees);
float	ConvertRadiansToDegrees(float radians);
float	CosDegrees(float degrees);
float	SinDegrees(float degrees);
float	TanDegrees(float degrees);
float	Atan2Degrees(float y, float x);
float	GetShortestAngularDispDegrees(float startDegrees, float endDegrees);
float	GetTurnedTowardDegrees(float currentDegrees, float goaldegrees, float maxDeltaDegrees);
float	GetAngleDegreesBetweenVectors2D(Vec2 const& a, Vec2 const& b);
float	GetAngleDegreesBetweenVectors3D(Vec3 const& a, Vec3 const& b);


//-----------------------------------------------------------------------------------------------
// Basic 2D and 3D utilities
float	GetDistance2D(Vec2 const& positionA, Vec2 const& positionB);
float	GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB);
float	GetDistance3D(Vec3 const& positionA, Vec3 const& positionB);
float	GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB);
float	GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB);
float	GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB);
int		GetTaxicabDistance2D(IntVec2 const& pointA, IntVec2 const& pointB);

//-----------------------------------------------------------------------------------------------
// Projection Utilities
float	GetProjectedLength2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto);
Vec2	GetProjectedVector2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto);

//-----------------------------------------------------------------------------------------------
// Shape Overlap
bool	DoAABBsOverlap2D(AABB2 boxA, AABB2 boxB);
bool	DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB);
bool	DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB);

//-----------------------------------------------------------------------------------------------
// Is Point Inside 2D Shape
bool	IsPointInsideDisc2D(Vec2 const& point, Vec2 const& discCenter, float discRadius);
bool	IsPointInsideOrientedSector2D(Vec2 const& point, Vec2 const& sectorTip, float sectorFwdDegrees, float sectorApertureDegrees, float sectorRadius);
bool	IsPointInsideDirectedSector2D(Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorFwdNormal, float sectorApertureDegrees, float sectorRadius);
bool	IsPointInsideAABB2(Vec2 point, AABB2 const& alignedBox);
bool	IsPointInsideOBB2D(Vec2 point, OBB2 const& orientedBox);
bool	IsPointInsideCapsule2D(Vec2 point, Vec2 boneStart, Vec2 boneEnd, float radius);
bool	IsPointInsideTriangle2D(Vec2 point, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2);
bool	IsPointInsideLineSegment2D(Vec2 referencePos, Vec2 start, Vec2 end);
bool	IsPointInsideInfiniteLine2D(Vec2 referencePos, Vec2 pointOnLine, Vec2 anotherPointOnLine);

//-----------------------------------------------------------------------------------------------
// Is Point Inside 3D Shape
bool	IsPointInsideAABB3D(Vec3 const& point, AABB3 const& box);
bool	IsPointInsideSphere3D(Vec3 const& point, Vec3 const& center, float radius);
bool	IsPointInsideZCylinder3D(Vec3 const& point, Vec2 cylinderACenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ);
bool	IsPointInsideOBB3D(Vec3 const& point, OBB3 const& box);
bool	IsPointInsidePlane3D(Vec3 const& point, Plane3 plane);

//-----------------------------------------------------------------------------------------------
// Get Nearest Point on 2D Shape
Vec2	GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius);
Vec2	GetNearestPointOnAABB2D(Vec2 referencePos, AABB2 const& alignedBox);
Vec2	GetNearestPointOnOBB2D(Vec2 referencePos, OBB2 const& orientedBox);
Vec2	GetNearestPointOnInfiniteLine2D(Vec2 referencePos, Vec2 pointOnLine, Vec2 anotherPointOnLine);
Vec2	GetNearestPointOnLineSegment2D(Vec2 referencePos, Vec2 start, Vec2 end);
Vec2	GetNearestPointOnCapsule2D(Vec2 referencePos, Vec2 boneStart, Vec2 boneEnd, float radius);
Vec2	GetNearestPointOnTriangle2D(Vec2 referencePos, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2);

//-----------------------------------------------------------------------------------------------
// Get Nearest Point on 3D Shape
Vec3	GetNearestPointOnAABB3D(Vec3 const& referencePos, AABB3 const& box);
Vec3	GetNearestPointOnSphere3D(Vec3 const& referencePos, Vec3 const& center, float radius);
Vec3	GetNearestPointOnZCylinder3D(Vec3 const& referencePos, Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ);
Vec3	GetNearestPointOnOBB3D(Vec3 const& referencePos, OBB3 const& box);

//-----------------------------------------------------------------------------------------------
// Push out of 2D Shape
bool	PushDiscOutOfFixedPoint2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint);
bool	PushDiscOutOfFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius);
bool	PushDiscsOutOfEachOther2D(Vec2& aCenter, float aRadius, Vec2& bCenter, float bRadius);
bool	PushDiscOutOfFixedAABB2D(Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox);

//-----------------------------------------------------------------------------------------------
// Do 3D Shapes Overlap
bool	DoAABBsOverlap3D(AABB3 const& boxA, AABB3 const& boxB);
bool	DoSpheresOverlap3D(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB);
bool	DoZCylindersOverlap3D(Vec2 cylinderACenterXY, float cylinderARadius, FloatRange cylinderMinMaxZ, Vec2 cylinderBCenterXY, float cylinderBRadius, FloatRange cylinderBMinMaxZ);
bool	DoSphereAndAABBOverlap3D(Vec3 sphereCenter, float sphereRadius, AABB3 box);
bool	DoZCylinderAndAABBOverlap3D(Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, AABB3 box);
bool	DoZCylinderAndSphereOverlap3D(Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, Vec3 sphereCenter, float sphereRadius);
bool	DoSphereAndOBBOverlap3D(Vec3 sphereCenter, float sphereRadius, OBB3 const& box);
bool	DoSphereAndPlaneOverlap3D(Vec3 sphereCenter, float sphereRadius, Plane3 const& plane);
bool	DoAABBAndPlaneOverlap3D(AABB3 const& box, Plane3 const& plane);
bool	DoOBBAndPlaneOverlap3D(OBB3 orientedBox, Plane3 const& plane);

//-----------------------------------------------------------------------------------------------
// Transformation Utilities
void	TransformPosition2D(Vec2& position, float uniformScale, float rotationDegrees, Vec2 const& translation);
void	TransformPositionXY3D(Vec3& position, float uniformScale, float rotationDegreesAboutZ, Vec2 const& translationXY);
void	TransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);
void	TransformPositionXY3D(Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);

//-----------------------------------------------------------------------------------------------
// Billboard Utilities
Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, const Vec3& billboardPosition, const Vec2& billboardScale = Vec2(1.f, 1.f));

//-----------------------------------------------------------------------------------------------
// Bytes Conversion
float NormalizeByte(unsigned char value);
unsigned char DenormalizeByte(float value);

//-----------------------------------------------------------------------------------------------
// Absolute Values function
float AbsValue(float a);
int AbsValue(int a);
double AbsValue(double a);

//-----------------------------------------------------------------------------------------------
// Comparison Functions
float GetMax(float a, float b);
float GetMin(float a, float b);
int GetMax(int a, int b);
int GetMin(int a, int b);

bool AreVectorsAlmostEqual(Vec3 compareA, Vec3 compareB);
bool AreVectorsAlmostEqual(Vec2 compareA, Vec2 compareB);
bool AreColorsEqual(Rgba8 compareA, Rgba8 compareB);