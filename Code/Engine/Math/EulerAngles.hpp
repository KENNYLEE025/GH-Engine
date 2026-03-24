#pragma once

#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
struct EulerAngles
{
public:
	EulerAngles() = default;
	EulerAngles(float yawDegrees, float pitchDegrees, float rollDegrees);

	Vec3 GetForwardDir_IFwd_JLeft_KUp() const;
	void GetAsVectors_IFwd_JLeft_KUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const;
	Mat44 GetAsMatrix_IFwd_JLeft_KUp() const;

	void operator+=(EulerAngles const& anglesToAdd);

	bool SetFromText(char const* text);

	friend EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction);

public:
	float m_yawDegrees = 0.f;
	float m_pitchDegrees = 0.f;
	float m_rollDegrees = 0.f;
};