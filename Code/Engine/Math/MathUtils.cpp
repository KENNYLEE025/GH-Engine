#include "MathUtils.hpp"
#include <cmath>
#include "Vec2.hpp"
#include "Vec3.hpp"

#define PI 3.14159265358979323846f

float ConvertDegreesToRadians(float degrees) 
{
	return degrees * (PI / 180.0f);
}
float ConvertRadiansToDegrees(float radians) {
	return radians * (180.0f / PI);
}

float CosDegrees(float degrees) {
	return cosf(ConvertDegreesToRadians(degrees));
}

float SinDegrees(float degrees) {
	return sinf(ConvertDegreesToRadians(degrees));
}

float Atan2Degrees(float y, float x) {
	return ConvertRadiansToDegrees(atan2f(y, x));
}

float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return sqrtf(deltaX * deltaX + deltaY * deltaY);
}

float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return (deltaX * deltaX + deltaY * deltaY);
}

float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	float deltaZ = positionB.z - positionA.z;
	return sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return sqrtf(deltaX * deltaX + deltaY * deltaY);
}

float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	float deltaZ = positionB.z - positionA.z;
	return (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB) {
	float deltaX = positionB.x - positionA.x;
	float deltaY = positionB.y - positionA.y;
	return (deltaX * deltaX + deltaY * deltaY);
}

bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB) {
	float distanceSquared = GetDistanceSquared2D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
}

bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB) {
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	float radiusSum = radiusA + radiusB;
	return distanceSquared <= (radiusSum * radiusSum);
}

void TransformPosition2D(Vec2& position, float uniformScale, float rotationDegrees, Vec2 const& translation) {
	// Scale
	position.x *= uniformScale;
	position.y *= uniformScale;
	
	// Rotate
	float cosTheta = CosDegrees(rotationDegrees);
	float sinTheta = SinDegrees(rotationDegrees);
	float rotatedX = position.x * cosTheta - position.y * sinTheta;
	float rotatedY = position.x * sinTheta + position.y * cosTheta;
	position.x = rotatedX;
	position.y = rotatedY;
	
	// Translate
	position.x += translation.x;
	position.y += translation.y;
}

void TransformPositionXY3D(Vec3& position, float uniformScale, float rotationDegreesAboutZ, Vec2 const& translationXY) {
	// Scale
	position.x *= uniformScale;
	position.y *= uniformScale;
	
	// Rotate about Z
	float cosTheta = CosDegrees(rotationDegreesAboutZ);
	float sinTheta = SinDegrees(rotationDegreesAboutZ);
	float rotatedX = position.x * cosTheta - position.y * sinTheta;
	float rotatedY = position.x * sinTheta + position.y * cosTheta;
	position.x = rotatedX;
	position.y = rotatedY;

	// Translate in XY plane
	position.x += translationXY.x;
	position.y += translationXY.y;
}

