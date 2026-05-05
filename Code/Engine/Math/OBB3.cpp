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
void OBB3::DrawCornerPoints(Vec3* out_eightCornerWorldPositions)
{
	if (out_eightCornerWorldPositions == nullptr)
	{
		return;
	}

	Vec3 i = m_iBasisNormal * m_halfDimensions.x;
	Vec3 j = m_jBasisNormal * m_halfDimensions.y;
	Vec3 k = m_kBasisNormal * m_halfDimensions.z;

	out_eightCornerWorldPositions[0] = m_center - i - j - k;
	out_eightCornerWorldPositions[1] = m_center + i - j - k;
	out_eightCornerWorldPositions[2] = m_center + i + j - k;
	out_eightCornerWorldPositions[3] = m_center - i + j - k;

	out_eightCornerWorldPositions[4] = m_center - i - j + k;
	out_eightCornerWorldPositions[5] = m_center + i - j + k;
	out_eightCornerWorldPositions[6] = m_center + i + j + k;
	out_eightCornerWorldPositions[7] = m_center - i + j + k;
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetLocalPosForWorldPos(Vec3 const& worldPos) const
{
	Vec3 displacementFromCenter = worldPos - m_center;

	float localX = DotProduct3D(displacementFromCenter, m_iBasisNormal);
	float localY = DotProduct3D(displacementFromCenter, m_jBasisNormal);
	float localZ = DotProduct3D(displacementFromCenter, m_kBasisNormal);

	return Vec3(localX, localY, localZ);
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetWorldPosForLocalPos(Vec3 const& localPos) const
{
	Vec3 worldPos = m_center;
	worldPos += m_iBasisNormal * localPos.x;
	worldPos += m_jBasisNormal * localPos.y;
	worldPos += m_kBasisNormal * localPos.z;

	return worldPos;
}

//-----------------------------------------------------------------------------------------------
void OBB3::RotateAboutCenter(float rotationDegrees)
{
	rotationDegrees;	//TODO
}