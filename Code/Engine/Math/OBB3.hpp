#pragma once

#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
struct OBB3
{
public:
	Vec3 m_center;
	Vec3 m_iBasisNormal;
	Vec3 m_jBasisNormal;
	Vec3 m_kBasisNormal;
	Vec3 m_halfDimensions;

public:
	OBB3() {}
	OBB3(Vec3 center, Vec3 iBasisNormal, Vec3 jBasisNormal, Vec3 kBasisNormal, Vec3 halfDimensions);
	~OBB3() {}

	
	Vec3 const	GetLocalPosForWorldPos(Vec3 const& worldPos) const;
	Vec3 const	GetWorldPosForLocalPos(Vec3 const& localPos) const;
	void		DrawCornerPoints(Vec3* out_eightCornerWorldPositions);
	void		RotateAboutCenter(float rotationDeltaDegrees);
};
