#pragma once

#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
struct Plane3
{
public:
	Plane3() = default;
	Plane3(Vec3 const& normal, float distanceFromOriginAlongNormal);
	Plane3(Vec3 const& normal, Vec3 const& pointOnPlane);

	Vec3 GetNearestPoint(Vec3 const& referencePos) const;
	float GetSignedAltitude(Vec3 const& referencePos) const;
	bool IsPointInFront(Vec3 const& point) const;

public:
	Vec3 m_normal = Vec3(0.f, 0.f, 1.f);
	float m_distanceFromOriginAlongNormal = 0.f;
};