#include "Engine/Renderer/Camera.hpp"

//-----------------------------------------------------------------------------------------------
Camera::Camera()
	: m_orthoBottomLeft(0.f, 0.f)
	, m_orthoTopRight(200.f, 100.f)
{
}

//-----------------------------------------------------------------------------------------------
void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight)
{
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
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