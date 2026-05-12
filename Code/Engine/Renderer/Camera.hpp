#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/AABB2.hpp"

enum CameraMode
{
	eMode_Orthographic,
	eMode_Perspective,

	eMode_Count
};

//------------------------------------------------------------------------------------------------
class Camera
{
public:
	
public:
	Camera();
	~Camera() = default;

	void			SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight, float near = 0.f, float far = 1.f);
	void			SetPerspectiveView(float aspect, float fov, float near, float far);

	void			SetPositionAndOrientation(const Vec3& position, const EulerAngles& orientation);
	void			SetPosition(const Vec3& position);
	Vec3			GetPosition() const;
	void			SetOrientation(const EulerAngles& orientation);
	EulerAngles		GetOrientation() const;

	Mat44			GetCameraToWorldTransform() const;
	Mat44			GetWorldToCameraTransform() const;
	Mat44			GetCameraToRenderTransform() const;
	Mat44			GetRenderToClipTransform() const;

	void			SetCameraToRenderTransform(const Mat44 m);

	
	Vec2			GetOrthoBottomLeft() const;
	Vec2			GetOrthoTopRight() const;
	void			Translate2D(Vec2 shakeValue);

	Mat44			GetOrthographicMatrix() const;
	Mat44			GetPerspectiveMatrix() const;
	Mat44			GetProjectionMatrix() const;

	void			UpdateOrientation(EulerAngles angle, float deltaSeconds);
	void			UpdatePosition(Vec3 position, float deltaSeconds);


	// Accessors and Mutators
	void			SetCameraMode(CameraMode mode);
	void			SetPerspectiveAspect(float aspect);
	void			SetPerspectiveFOV(float fov);
	void			SetPerspectiveNear(float zNear);
	void			SetPerspectiveFar(float zFar);

	CameraMode		GetCameraMode() const;
	float			GetPerspectiveAspect() const;
	float			GetPerspectiveFOV() const;
	float			GetPerspectiveNear() const;
	float			GetPerspectiveFar() const;

	void			SetViewport(AABB2 const& viewport);
	AABB2 const&	GetViewport() const;


protected:
	CameraMode	m_mode = eMode_Orthographic;

	Vec3		m_position;
	EulerAngles m_orientation;

	Vec2		m_orthoBottomLeft;
	Vec2		m_orthoTopRight;
	float		m_orthoNear = 0.f;
	float		m_orthoFar = 0.f;

	float		m_perspectiveAspect = 0.f;
	float		m_perspectiveFOV = 0.f;
	float		m_perspectiveNear = 0.f;
	float		m_perspectiveFar = 0.f;

	Mat44		m_cameraToRenderTransform;

	AABB2 m_viewport;
};