#include "Engine/Math/OBB3.hpp"

#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
OBB3::OBB3(Vec3 center, Vec3 iBasisNormal, Vec3 jBasisNormal, Vec3 kBasisNormal, Vec3 halfDimensions)
{
	m_center = center;
	m_iBasisNormal = iBasisNormal.GetNormalized();
	m_jBasisNormal = jBasisNormal.GetNormalized();
	m_kBasisNormal = kBasisNormal.GetNormalized();
	m_halfDimensions = halfDimensions;
}

//-----------------------------------------------------------------------------------------------
void OBB3::DrawCornerPoints(Vec3* out_fourCornerWorldPositions)
{
	out_fourCornerWorldPositions;
	//TODO
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetLocalPosForWorldPos(Vec3 const& worldPos) const
{
	//TODO
	return worldPos;
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetWorldPosForLocalPos(Vec3 const& localPos) const
{
	return localPos;
}

//-----------------------------------------------------------------------------------------------
void OBB3::RotateAboutCenter(float rotationDegrees)
{
	rotationDegrees;
}