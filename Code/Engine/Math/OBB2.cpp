#include "Engine/Math/OBB2.hpp"

#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
OBB2::OBB2(Vec2 center, Vec2 iBasisNormal, Vec2 halfDimensions)
{
	m_center = center;
	m_iBasisNormal = iBasisNormal.GetNormalized();
	m_halfDimensions = halfDimensions;
}

//-----------------------------------------------------------------------------------------------
void OBB2::DrawCornerPoints(Vec2* out_fourCornerWorldPositions)
{
	Vec2 iBasis = m_iBasisNormal;
	Vec2 jBasis = m_iBasisNormal.GetRotated90Degrees();
	out_fourCornerWorldPositions[0] = m_center + (-iBasis - jBasis);
	out_fourCornerWorldPositions[1] = m_center + (iBasis - jBasis); 
	out_fourCornerWorldPositions[2] = m_center + (-iBasis + jBasis);
	out_fourCornerWorldPositions[3] = m_center + (iBasis + jBasis); 
}

//-----------------------------------------------------------------------------------------------
Vec2 const OBB2::GetLocalPosForWorldPos(Vec2 const& worldPos) const
{
	Vec2 direction = worldPos - m_center;
	Vec2 iBasis = m_iBasisNormal;
	Vec2 jBasis = m_iBasisNormal.GetRotated90Degrees();
	float localX = DotProduct2D(direction, iBasis);
	float localY = DotProduct2D(direction, jBasis);

	return Vec2(localX, localY);
}

//-----------------------------------------------------------------------------------------------
Vec2 const OBB2::GetWorldPosForLocalPos(Vec2 const& localPos) const
{
	Vec2 iBasis = m_iBasisNormal; 
	Vec2 jBasis = iBasis.GetRotated90Degrees(); 
	return m_center + (iBasis * localPos.x) + (jBasis * localPos.y);
}

//-----------------------------------------------------------------------------------------------
void OBB2::RotateAboutCenter(float rotationDegrees)
{
	m_iBasisNormal = m_iBasisNormal.GetRotatedByDegrees(rotationDegrees).GetNormalized();
}