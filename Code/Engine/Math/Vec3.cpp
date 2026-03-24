#include "Engine/Math/Vec3.hpp"

#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

#include <cmath>

//-----------------------------------------------------------------------------------------------
Vec3::Vec3( Vec3 const& copy )
	: x(copy.x)
	, y(copy.y)
	, z(copy.z)
{
}

//-----------------------------------------------------------------------------------------------
Vec3::Vec3( float initialX, float initialY, float initialZ )
	: x(initialX)
	, y(initialY)
	, z(initialZ)
{
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator + ( Vec3 const& vecToAdd ) const
{
	return Vec3(x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z);	
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator-( Vec3 const& vecToSubtract ) const
{
	return Vec3(x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator-() const
{
	return Vec3(-x, -y, -z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator*( float uniformScale ) const
{
	return Vec3( x * uniformScale, y * uniformScale, z * uniformScale );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator*(Vec3 const& vecToMultiply) const
{
	return Vec3(x * vecToMultiply.x, y * vecToMultiply.y, z * vecToMultiply.z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator/( float inverseScale ) const
{
	return Vec3(x / inverseScale, y / inverseScale, z / inverseScale);
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator+=( Vec3 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator-=( Vec3 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
	z *= uniformScale;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator/=( const float uniformDivisor )
{
	x /= uniformDivisor;
	y /= uniformDivisor;
	z /= uniformDivisor;
}

//-----------------------------------------------------------------------------------------------
void Vec3::operator=( Vec3 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

//-----------------------------------------------------------------------------------------------
const Vec3 Vec3::MakeFromPolarRadians(float pitchRadians, float yawRadians, float length)
{
	float xRadians = length * SinDegrees(pitchRadians) * CosDegrees(yawRadians);
	float yRadians = length * SinDegrees(pitchRadians) * SinDegrees(yawRadians);
	float zRadians = length * CosDegrees(pitchRadians);
	return Vec3(xRadians, yRadians, zRadians);
}

//-----------------------------------------------------------------------------------------------
const Vec3 Vec3::MakeFromPolarDegrees(float pitchDegrees, float yawDegrees, float length)
{
	float xDegrees = length * SinDegrees(pitchDegrees) * CosDegrees(yawDegrees);
	float yDegrees = length * SinDegrees(pitchDegrees) * SinDegrees(yawDegrees);
	float zDegrees = length * CosDegrees(pitchDegrees);
	return Vec3(xDegrees, yDegrees, zDegrees);
}

//-----------------------------------------------------------------------------------------------
Vec3 const operator*( float uniformScale, Vec3 const& vecToScale )
{
	return Vec3(vecToScale.x * uniformScale, vecToScale.y * uniformScale, vecToScale.z * uniformScale);
}

//-----------------------------------------------------------------------------------------------
bool Vec3::operator==( Vec3 const& compare ) const
{
	if (x == compare.x && y == compare.y && z == compare.z)
	{ 
		return true;
	}
	
	return false;
}

//-----------------------------------------------------------------------------------------------
bool Vec3::operator!=( Vec3 const& compare ) const
{
	return x != compare.x || y != compare.y || z != compare.z;
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLength() const
{
	return sqrtf((x * x) + (y * y) + (z * z));	
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthXY() const
{
	return sqrtf((x * x) + (y * y));	
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthSquared() const
{
	return (x * x) + (y * y) + (z * z);			
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthXYSquared() const
{
	return (x * x) + (y * y);			
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutZDegrees() const
{
	
	return atan2f(y, x) * (180.f / PI);
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutZRadians() const
{
	return atan2f(y, x);							
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const
{
	float length = GetLengthXY();
	float currentAngle = GetOrientationAboutZDegrees();
	float newAngle = currentAngle + rotationDegreesAboutZ;
	return Vec3(length * cosf(newAngle * (PI / 180.f)), length * sinf(newAngle * (PI / 180.f)), z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutZRadians(float rotationRadiansAboutZ) const
{
	float length = GetLengthXY();
	float currentAngle = GetOrientationAboutZRadians();
	float newAngle = currentAngle + rotationRadiansAboutZ;
	return Vec3(length * cosf(newAngle), length * sinf(newAngle), z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetClamped(float maxLength) const
{
	float length = GetLength();
	if (length > maxLength)
	{
		return GetNormalized() * maxLength;
	}
	return *this;
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetNormalized() const
{
	float length = GetLength();
	if (length == 0.f)
		return Vec3(0.f, 0.f, 0.f);
	return Vec3(x / length, y / length, z / length);
}

//-----------------------------------------------------------------------------------------------
bool Vec3::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 3)
	{
		x = static_cast<float>(atof(stringWithoutCommas[0].c_str()));
		y = static_cast<float>(atof(stringWithoutCommas[1].c_str()));
		z = static_cast<float>(atof(stringWithoutCommas[2].c_str()));
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::ZERO = Vec3(0.f, 0.f, 0.f);
