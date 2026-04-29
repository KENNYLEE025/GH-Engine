#include "Engine/Renderer/Camera.hpp"

//-----------------------------------------------------------------------------------------------
Camera::Camera()
	: m_orthoBottomLeft(0.f, 0.f)
	, m_orthoTopRight(200.f, 100.f)
	, m_viewport(Vec2(0.f, 0.f), Vec2(1.f, 1.f))
{
	m_cameraToRenderTransform = Mat44();
	m_mode = eMode_Orthographic;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight, float near, float far)
{
	m_mode = eMode_Orthographic;
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
	m_orthoFar = far;
	m_orthoNear = near;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPerspectiveView(float aspect, float fov, float near, float far)
{
	m_mode = eMode_Perspective;
	m_perspectiveAspect = aspect;
	m_perspectiveFOV = fov;
	m_perspectiveNear = near;
	m_perspectiveFar = far;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPositionAndOrientation(const Vec3& position, const EulerAngles& orientation)
{
	m_position = position;
	m_orientation = orientation;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPosition(const Vec3& position)
{
	m_position = position;
}

//-----------------------------------------------------------------------------------------------
Vec3 Camera::GetPosition() const
{
	return m_position;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetOrientation(const EulerAngles& orientation)
{
	m_orientation = orientation;
}

//-----------------------------------------------------------------------------------------------
EulerAngles Camera::GetOrientation() const
{
	return m_orientation;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetCameraToWorldTransform() const
{
	Mat44 result = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
	result.SetTranslation3D(m_position);
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetWorldToCameraTransform() const
{
	return GetCameraToWorldTransform().GetOrthonormalInverse();
}

//-----------------------------------------------------------------------------------------------
void Camera::SetCameraToRenderTransform(const Mat44 m)
{
	m_cameraToRenderTransform = m;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetCameraToRenderTransform() const
{
	return m_cameraToRenderTransform;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetRenderToClipTransform() const
{
	return GetProjectionMatrix();
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoBottomLeft() const
{
	return m_orthoBottomLeft;
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoTopRight() const
{
	return m_orthoTopRight;
}

//-----------------------------------------------------------------------------------------------
void Camera::Translate2D(Vec2 shakeValue)
{
	m_orthoBottomLeft += shakeValue;
	m_orthoTopRight += shakeValue;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetOrthographicMatrix() const
{
	return Mat44::MakeOrthoProjection(m_orthoBottomLeft.x, m_orthoTopRight.x, m_orthoBottomLeft.y, m_orthoTopRight.y, m_orthoNear, m_orthoFar);
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetPerspectiveMatrix() const
{
	return Mat44::MakePerspectiveProjection(m_perspectiveFOV, m_perspectiveAspect, m_perspectiveNear, m_perspectiveFar);
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetProjectionMatrix() const
{
	if (m_mode == eMode_Orthographic)
	{
		return GetOrthographicMatrix();
	}
	if (m_mode == eMode_Perspective)
	{
		return GetPerspectiveMatrix();
	}
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
void Camera::UpdateOrientation(EulerAngles angle, float deltaSeconds)
{
	m_orientation.m_pitchDegrees += angle.m_pitchDegrees * deltaSeconds;
	m_orientation.m_yawDegrees += angle.m_yawDegrees * deltaSeconds;
	m_orientation.m_rollDegrees += angle.m_rollDegrees * deltaSeconds;
}

void Camera::UpdatePosition(Vec3 position, float deltaSeconds)
{
	m_position.x += position.x * deltaSeconds;
	m_position.y += position.y * deltaSeconds;
	m_position.z += position.z * deltaSeconds;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetCameraMode(CameraMode mode)
{
	m_mode = mode;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPerspectiveAspect(float aspect)
{
	m_perspectiveAspect = aspect;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPerspectiveFOV(float fov)
{
	m_perspectiveFOV = fov;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPerspectiveNear(float zNear)
{
	m_perspectiveNear = zNear;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPerspectiveFar(float zFar)
{
	m_perspectiveFar = zFar;
}

//-----------------------------------------------------------------------------------------------
CameraMode Camera::GetCameraMode() const
{
	return m_mode;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveAspect() const
{
	return m_perspectiveAspect;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveFOV() const
{
	return m_perspectiveFOV;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveNear() const
{
	return m_perspectiveNear;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveFar() const
{
	return m_perspectiveFar;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetViewport(AABB2 const& viewport)
{
	m_viewport = viewport;
}

//-----------------------------------------------------------------------------------------------
AABB2 const& Camera::GetViewport() const
{
	return m_viewport;
}

