#include "Engine/Math/Plane3.hpp"

#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
Plane3::Plane3(Vec3 const& normal, float distanceFromOriginAlongNormal)
{
	m_normal = normal.GetNormalized();
	m_distanceFromOriginAlongNormal = distanceFromOriginAlongNormal;
}

//-----------------------------------------------------------------------------------------------
Plane3::Plane3(Vec3 const& normal, Vec3 const& pointOnPlane)
{
	m_normal = normal.GetNormalized();
	m_distanceFromOriginAlongNormal = DotProduct3D(pointOnPlane, m_normal);
}

//-----------------------------------------------------------------------------------------------
float Plane3::GetSignedAltitude(Vec3 const& referencePos) const
{
	return DotProduct3D(referencePos, m_normal) - m_distanceFromOriginAlongNormal;
}

//-----------------------------------------------------------------------------------------------
Vec3 Plane3::GetNearestPoint(Vec3 const& referencePos) const
{
	float signedAltitude = GetSignedAltitude(referencePos);
	Vec3 nearestPoint = referencePos - (m_normal * signedAltitude);
	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
bool Plane3::IsPointInFront(Vec3 const& point) const
{
	float signedAltitude = GetSignedAltitude(point);
	return signedAltitude > 0.f;
}