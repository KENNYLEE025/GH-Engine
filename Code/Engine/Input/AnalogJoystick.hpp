#pragma once
#include "Engine/Math/Vec2.hpp"

//-------------------------------------------------------------------------
class AnalogJoystick 
{
public:
	Vec2	GetPosition() const;
	float	GetMagnitude() const;
	float	GetOrientationDegrees() const;

	Vec2	GetRawUncorrectedPosition() const;
	float	GetInnerDeadZoneFraction() const;
	float	GetOuterDeadZoneFraction() const;

	void	Reset();
	void	SetDeadZoneThresholds(float normalizedInnerDeadzoneThreshold, float normalizedOuterDeadzoneThreshold);
	void	UpdatePosition(float rawNormalizedX, float rawNormalizedY);

protected:
	Vec2	m_rawPosition;						// Flaky; does not rest at zero (or consistently snap to rest position)
	Vec2	m_correctedPosition;				// Deadzone-corrected position
	float	m_innerDeadZoneFraction = 0.30f;	// if R < 30%, R = 0; "input range start" for corrective range map
	float	m_outerDeadZoneFraction = 0.95f;	// if R > 95%, R = 1; "input range end" for corrective range map
};