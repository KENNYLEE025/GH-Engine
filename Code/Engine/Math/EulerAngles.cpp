#include "Engine/Math/EulerAngles.hpp"

#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
EulerAngles::EulerAngles(float yawDegrees, float pitchDegrees, float rollDegrees)
{
	m_yawDegrees = yawDegrees;
	m_pitchDegrees = pitchDegrees;
	m_rollDegrees = rollDegrees;
}

//-----------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetForwardDir_IFwd_JLeft_KUp() const
{
	float cy = CosDegrees(m_yawDegrees);
	float sy = SinDegrees(m_yawDegrees);
	float cp = CosDegrees(m_pitchDegrees);
	float sp = SinDegrees(m_pitchDegrees);

	return Vec3(cy * cp, sy * cp, -sp);
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::GetAsVectors_IFwd_JLeft_KUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const
{
	Mat44 eulerMatrix;
	eulerMatrix.AppendZRotation(m_yawDegrees);
	eulerMatrix.AppendYRotation(m_pitchDegrees);
	eulerMatrix.AppendXRotation(m_rollDegrees);

	out_forwardIBasis	= eulerMatrix.GetIBasis3D();
	out_leftJBasis		= eulerMatrix.GetJBasis3D();
	out_upKBasis		= eulerMatrix.GetKBasis3D();
}

//-----------------------------------------------------------------------------------------------
Mat44 EulerAngles::GetAsMatrix_IFwd_JLeft_KUp() const
{
	Mat44 result;
	result.AppendZRotation(m_yawDegrees);
	result.AppendYRotation(m_pitchDegrees);
	result.AppendXRotation(m_rollDegrees);
	return result;
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::operator+=(EulerAngles const& anglesToAdd)
{
	m_yawDegrees += anglesToAdd.m_yawDegrees;
	m_pitchDegrees += anglesToAdd.m_pitchDegrees;
	m_rollDegrees += anglesToAdd.m_rollDegrees;
}

//-----------------------------------------------------------------------------------------------
bool EulerAngles::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 2)
	{
		m_yawDegrees = static_cast<float>(atof(stringWithoutCommas[0].c_str()));
		m_pitchDegrees = static_cast<float>(atof(stringWithoutCommas[1].c_str()));
		m_rollDegrees = static_cast<float>(atof(stringWithoutCommas[2].c_str()));
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction)
{
	EulerAngles angle;

	float shortestYawAngularDisplacement = GetShortestAngularDispDegrees(from.m_yawDegrees, to.m_yawDegrees);
	angle.m_yawDegrees = from.m_yawDegrees + (shortestYawAngularDisplacement * lerpFraction);
	if (angle.m_yawDegrees < 0.f)
	{
		angle.m_yawDegrees += 360.f;
	}

	angle.m_pitchDegrees = Interpolate(from.m_pitchDegrees, to.m_pitchDegrees, lerpFraction);
	angle.m_rollDegrees = Interpolate(from.m_rollDegrees, to.m_rollDegrees, lerpFraction);

	return angle;
}