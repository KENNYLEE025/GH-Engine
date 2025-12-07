#include "Engine/Math/Vec2.hpp"

#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

#include <cmath>

//-----------------------------------------------------------------------------------------------
constexpr float PI = 3.14159265358979323846f;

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
Vec2 const Vec2::GetReflected(Vec2 const& normalOfSurfaceToReflectOff) const
{
	Vec2 vectorToReflect = Vec2(x, y);

	float projectedLength = DotProduct2D(vectorToReflect, normalOfSurfaceToReflectOff);
	Vec2 parallelVector = projectedLength * normalOfSurfaceToReflectOff;
	Vec2 tangentVector = vectorToReflect - parallelVector;
	Vec2 reflectedVector = tangentVector + (-1 * parallelVector);

	return reflectedVector;
}

//-----------------------------------------------------------------------------------------------
void Vec2::Reflect(Vec2 const& normalOfSurfaceToReflectOff)
{
	// Reflect the vector that is being passed to this function
	*this = GetReflected(normalOfSurfaceToReflectOff);
}

//-----------------------------------------------------------------------------------------------
bool Vec2::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 2)
	{
		x = static_cast<float>(atof(stringWithoutCommas[0].c_str()));
		y = static_cast<float>(atof(stringWithoutCommas[1].c_str()));
		return true;
	}
	return false;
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

//-----------------------------------------------------------------------------------------------
float Vec2::GetLength() const
{
	return sqrtf((x * x) + (y * y));	
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetLengthSquared() const
{
	return (x * x) + (y * y);			
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetOrientationDegrees() const
{
	// Work with PI
	return atan2f(y, x) * (180.f / PI);
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetOrientationRadians() const
{
	return atan2f(y, x);							
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotated90Degrees() const
{
	return Vec2(-y, x);								
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedMinus90Degrees() const
{
	return Vec2(y, -x);								
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByDegrees(float deltaDegrees) const
{
	float length = GetLength();									
	float currentAngle = GetOrientationDegrees();
	float newAngle = currentAngle + deltaDegrees;
	return MakeFromPolarDegrees(newAngle, length);	
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByRadians(float deltaRadians) const
{
	float length = GetLength();
	float currentAngle = GetOrientationRadians();
	float newAngle = currentAngle + deltaRadians;
	return Vec2::MakeFromPolarRadians(newAngle, length);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetNormalized() const
{
	float length = GetLength();
	if (length == 0.f)
	{
		return Vec2(0.f, 0.f);
	}

	return Vec2(x / length, y / length);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetClamped(float maxLength) const
{
	float length = GetLength();
	if (length > maxLength)
	{
		return GetNormalized() * maxLength;
	}
	return *this;
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetOrientationDegrees(float newOrientationDegrees)
{
	float length = GetLength();
	x = length * cosf(newOrientationDegrees * (PI / 180.f));
	y = length * sinf(newOrientationDegrees * (PI / 180.f));
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetOrientationRadians(float newOrientationRadians)
{
	float length = GetLength();
	x = length * cosf(newOrientationRadians);	
	y = length * sinf(newOrientationRadians);	
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetPolarDegrees(float orientationDegrees, float length)
{
	x = length * cosf(orientationDegrees * (PI / 180.f));
	y = length * sinf(orientationDegrees * (PI / 180.f));
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetPolarRadians(float orientationRadians, float length)
{
	x = length * cosf(orientationRadians);
	y = length * sinf(orientationRadians);
}

//-----------------------------------------------------------------------------------------------
void Vec2::Rotate90Degrees()
{
	float oldX = x;
	x = -y;			
	y = oldX;		
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateMinus90Degrees()
{
	float oldX = x;	
	x = y;			
	y = -oldX;		
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateByDegrees(float deltaDegrees)
{
	float length = GetLength();
	float currentAngle = GetOrientationDegrees();
	float newAngle = currentAngle + deltaDegrees;
	x = length * cosf(newAngle * (PI / 180.f));
	y = length * sinf(newAngle * (PI / 180.f));
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateByRadians(float deltaRadians)
{
	float length = GetLength();
	float currentAngle = GetOrientationRadians();
	float newAngle = currentAngle + deltaRadians;
	x = length * cosf(newAngle);
	y = length * sinf(newAngle);
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetLength(float newLength)
{
	float currentLength = GetLength();
	if (currentLength == 0.f)
	{
		return;
	}

	float scale = newLength / currentLength;
	x *= scale;
	y *= scale;
}

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
void Vec2::Normalize()
{
	float length = GetLength();
	if (length == 0.f)
	{
		return;
	}

	x /= length;
	y /= length;
}

//-----------------------------------------------------------------------------------------------
float Vec2::NormalizeAndGetPreviousLength()
{
	float length = GetLength();
	if (length == 0.f)
	{
		return 0.f;
	}

	x /= length;
	y /= length;
	return length;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromPolarRadians(float angleRadians, float length)
{
	return Vec2(length * cosf(angleRadians), length * sinf(angleRadians));
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromPolarDegrees(float angleDegrees, float length)
{
	return Vec2(length * cosf(angleDegrees * (PI / 180.f)), length * sinf(angleDegrees * (PI / 180.f)));
}