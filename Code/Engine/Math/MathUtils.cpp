#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

#include <cmath>

constexpr float PI = 3.14159265358979323846f;

//-----------------------------------------------------------------------------------------------
float ConvertDegreesToRadians(float degrees) 
{
	return degrees * (PI / 180.0f);
}

//-----------------------------------------------------------------------------------------------
float ConvertRadiansToDegrees(float radians) {
	return radians * (180.0f / PI);
}

//-----------------------------------------------------------------------------------------------
float CosDegrees(float degrees) {
	return cosf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float SinDegrees(float degrees) {
	return sinf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float Atan2Degrees(float y, float x) {
	return ConvertRadiansToDegrees(atan2f(y, x));
}

//-----------------------------------------------------------------------------------------------
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return sqrtf(deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return (deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	float deltaZ = positionB.z - positionA.z;
	return sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return sqrtf(deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	float deltaZ = positionB.z - positionA.z;
	return (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return (deltaX * deltaX + deltaY * deltaY);
}

//-----------------------------------------------------------------------------------------------
bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB) {
	float distanceSquared = GetDistanceSquared2D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB) {
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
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
float GetClamped(float value, float minValue, float maxValue) {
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
float GetClampedZeroToOne(float value) {
	return GetClamped(value, 0.f, 1.f);
}

//-----------------------------------------------------------------------------------------------
float Interpolate(float start, float end, float fractionTowardEnd) {
	return start + (end - start) * fractionTowardEnd;
}

//-----------------------------------------------------------------------------------------------
float GetFractionWithinRange(float value, float rangeStart, float rangeEnd) {
	if (rangeStart == rangeEnd) {
		return 0.f;
	}
	return (value - rangeStart) / (rangeEnd - rangeStart);
}

//-----------------------------------------------------------------------------------------------
float RangeMap(float value, float inStart, float inEnd, float outStart, float outEnd) {
	float fraction = GetFractionWithinRange(value, inStart, inEnd);
	return Interpolate(outStart, outEnd, fraction);
}

//-----------------------------------------------------------------------------------------------
float RangeMapClamped(float value, float inStart, float inEnd, float outStart, float outEnd) {
	float fraction = GetFractionWithinRange(value, inStart, inEnd);
	fraction = GetClampedZeroToOne(fraction);
	return Interpolate(outStart, outEnd, fraction);
}

//-----------------------------------------------------------------------------------------------
int RoundDownToInt(float value) {
	return static_cast<int>(floorf(value));
}

//-----------------------------------------------------------------------------------------------
float DotProduct2D(Vec2 const& a, Vec2 const& b) {
	return a.x * b.x + a.y * b.y;
}

//-----------------------------------------------------------------------------------------------
float CrossProduct2D(Vec2 const& a, Vec2 const& b) {
	return a.x * b.y - a.y * b.x;
}

//-----------------------------------------------------------------------------------------------
float GetShortestAngularDispDegrees(float startDegrees, float endDegrees) {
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
float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees) {
	float delta = GetShortestAngularDispDegrees(currentDegrees, goalDegrees);
	if (fabsf(delta) <= maxDeltaDegrees) {
		return goalDegrees;
	}
	if (delta > 0.f) {
		return currentDegrees + maxDeltaDegrees;
	}
	else {
		return currentDegrees - maxDeltaDegrees;
	}
}