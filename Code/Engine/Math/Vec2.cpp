#include "Engine/Math/Vec2.hpp"

#include <cmath>
//#include "Engine/Math/MathUtils.hpp"
//#include "Engine/Core/EngineCommon.hpp"


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( Vec2 const& copy )
	: x(copy.x)
	, y(copy.y)
{
}


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( float initialX, float initialY )
	: x(initialX)
	, y(initialY)
{
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator + ( Vec2 const& vecToAdd ) const
{
	return Vec2(x + vecToAdd.x, y + vecToAdd.y );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-( Vec2 const& vecToSubtract ) const
{
	return Vec2(x - vecToSubtract.x, y - vecToSubtract.y );
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-() const
{
	return Vec2(-x, -y);
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*( float uniformScale ) const
{
	return Vec2( x * uniformScale, y * uniformScale );
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*(Vec2 const& vecToMultiply) const
{
	return Vec2(x * vecToMultiply.x, y * vecToMultiply.y);
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator/( float inverseScale ) const
{
	return Vec2(x / inverseScale, y / inverseScale);
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator+=( Vec2 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator-=( Vec2 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator/=( const float uniformDivisor )
{
	x /= uniformDivisor;
	y /= uniformDivisor;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator=( Vec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}


//-----------------------------------------------------------------------------------------------
Vec2 const operator*( float uniformScale, Vec2 const& vecToScale )
{
	return Vec2(vecToScale.x * uniformScale, vecToScale.y * uniformScale);
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator==( Vec2 const& compare ) const
{
	return x == compare.x && y == compare.y;
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator!=( Vec2 const& compare ) const
{
	return x != compare.x || y != compare.y;
}

// MP1-A02
float Vec2::GetLength() const
{
	return sqrtf((x * x) + (y * y));	// Length = sqrt(x^2 + y^2)
}

float Vec2::GetLengthSquared() const
{
	return (x * x) + (y * y);			// Length^2 = x^2 + y^2
}

float Vec2::GetOrientationDegrees() const
{
	// Work with PI
	return atan2f(y, x) * (180.f / 3.14159265f);	// atan2f returns radians, convert to degrees (180/PI)
}

float Vec2::GetOrientationRadians() const
{
	return atan2f(y, x);							// atan2f returns radians
}

Vec2 const Vec2::GetRotated90Degrees() const
{
	return Vec2(-y, x);								// 90deg: (x, y) -> (-y, x)
}

Vec2 const Vec2::GetRotatedMinus90Degrees() const
{
	return Vec2(y, -x);								// -90deg: (x, y) -> (y, -x)
}

Vec2 const Vec2::GetRotatedByDegrees(float deltaDegrees) const
{
	float length = GetLength();									// 
	float currentAngle = GetOrientationDegrees();
	float newAngle = currentAngle + deltaDegrees;
	return Vec2::Vec2_MakeFromPolarDegrees(newAngle, length);	// 
}

Vec2 const Vec2::GetRotatedByRadians(float deltaRadians) const
{
	float length = GetLength();
	float currentAngle = GetOrientationRadians();
	float newAngle = currentAngle + deltaRadians;
	return Vec2::Vec2_MakeFromPolarRadians(newAngle, length);
}

Vec2 const Vec2::GetNormalized() const
{
	float length = GetLength();
	if (length == 0.f)
		return Vec2(0.f, 0.f);
	return Vec2(x / length, y / length);
}

Vec2 const Vec2::GetClamped(float maxLength) const
{
	float length = GetLength();
	if (length > maxLength)
	{
		return GetNormalized() * maxLength;
	}
	return *this;
}

void Vec2::SetOrientationDegrees(float newOrientationDegrees)
{
	float length = GetLength();
	x = length * cosf(newOrientationDegrees * (3.14159265f / 180.f));		// x = length * cos(pi/180)
	y = length * sinf(newOrientationDegrees * (3.14159265f / 180.f));		// y = length * sin(pi/180)
}

void Vec2::SetOrientationRadians(float newOrientationRadians)
{
	float length = GetLength();
	x = length * cosf(newOrientationRadians);	// x = length * cos(angle in radians)
	y = length * sinf(newOrientationRadians);	// y = length * sin(angle in radians)
}

void Vec2::SetPolarDegrees(float orientationDegrees, float length /*= 1.f*/)
{
	x = length * cosf(orientationDegrees * (3.14159265f / 180.f));
	y = length * sinf(orientationDegrees * (3.14159265f / 180.f));
}

void Vec2::SetPolarRadians(float orientationRadians, float length /*= 1.f*/)
{
	x = length * cosf(orientationRadians);
	y = length * sinf(orientationRadians);
}

void Vec2::Rotate90Degrees()
{
	float oldX = x;
	x = -y;			// Swap and negate
	y = oldX;		// Swap
}

void Vec2::RotateMinus90Degrees()
{
	float oldX = x;	
	x = y;			// Swap
	y = -oldX;		// Swap and negate
}

void Vec2::RotateByDegrees(float deltaDegrees)
{
	float length = GetLength();
	float currentAngle = GetOrientationDegrees();
	float newAngle = currentAngle + deltaDegrees;
	x = length * cosf(newAngle * (3.14159265f / 180.f));
	y = length * sinf(newAngle * (3.14159265f / 180.f));
}

void Vec2::RotateByRadians(float deltaRadians)
{
	float length = GetLength();
	float currentAngle = GetOrientationRadians();
	float newAngle = currentAngle + deltaRadians;
	x = length * cosf(newAngle);
	y = length * sinf(newAngle);
}

void Vec2::SetLength(float newLength)
{
	float currentLength = GetLength();
	if (currentLength == 0.f)
		return;
	float scale = newLength / currentLength;
	x *= scale;
	y *= scale;
}


void Vec2::ClampLength(float maxLength)
{
	float currentLength = GetLength();
	if (currentLength > maxLength)
	{
		float scale = maxLength / currentLength;
		x *= scale;
		y *= scale;
	}
}

// This function modifies the current vector to have a length of 1 (if possible). Returns 0 if the vector's length is zero.
void Vec2::Normalize()
{
	float length = GetLength();
	if (length == 0.f)
		return;
	x /= length;
	y /= length;
}

float Vec2::NormalizeAndGetPreviousLength()
{
	float length = GetLength();
	if (length == 0.f)
		return 0.f;
	x /= length;
	y /= length;
	return length;
}

Vec2 const Vec2::Vec2_MakeFromPolarRadians(float angleRadians, float length /*= 1.f*/)
{
	return Vec2(length * cosf(angleRadians), length * sinf(angleRadians));
}

Vec2 const Vec2::Vec2_MakeFromPolarDegrees(float angleDegrees, float length /*= 1.f*/)
{
	return Vec2(length * cosf(angleDegrees * (3.14159265f / 180.f)), length * sinf(angleDegrees * (3.14159265f / 180.f)));
}

