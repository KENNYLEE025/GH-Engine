#include "Engine/Math/OBB2.hpp"

//-----------------------------------------------------------------------------------------------
OBB2::OBB2(Vec2 center, Vec2 iBasisNormal, Vec2 halfDimensions)
{
	m_center = center;
	m_iBasisNormal = iBasisNormal.GetNormalized();
	m_halfDimensions = halfDimensions;
}

//TODO
//-----------------------------------------------------------------------------------------------
void OBB2::DrawCornerPoints(Vec2* out_fourCornerWorldPositions)
{
	out_fourCornerWorldPositions;
}

//-----------------------------------------------------------------------------------------------
Vec2 const OBB2::GetLocalPosForWorldPos(Vec2 const& worldPos) const
{
	return worldPos;
}

//-----------------------------------------------------------------------------------------------
Vec2 const OBB2::GetWorldPosForLocalPos(Vec2 const& localPos) const
{
	return localPos;
}

//TODO
//-----------------------------------------------------------------------------------------------
void OBB2::RotateAboutCenter(float rotationDegrees)
{
	rotationDegrees;
}