#include "Engine/Math/EulerAngles.hpp"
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

	float x = cy * cp;
	float y = sy * cp;
	float z = cp * -sp;

	return Vec3(x, y, z);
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
EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction)
{
	EulerAngles angle;
	return angle;
}
