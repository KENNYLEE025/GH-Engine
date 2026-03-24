#pragma once

//-----------------------------------------------------------------------------------------------
struct Vec3
{
public:
	float x = 0.f;		
	float y = 0.f;
	float z = 0.f;

public:
	// Construction/Destruction
	~Vec3() {}																// destructor (do nothing)
	Vec3() {}																// default constructor (do nothing)
	Vec3(Vec3 const& copyFrom);												// copy constructor (from another vec3)
	explicit Vec3(float initialX, float initialY, float initialZ);			// explicit constructor (from x, y, z)

	// Operators (const methods)
	bool 		operator==(Vec3 const& compare) const;						// vec3 == vec3
	bool 		operator!=(Vec3 const& compare) const;						// vec3 != vec3
	Vec3 const  operator+(Vec3 const& vecToAdd) const;						// vec3 + vec3
	Vec3 const  operator-(Vec3 const& vecToSubtract) const;					// vec3 - vec3
	Vec3 const  operator-() const;											// -vec3, i.e. "unary negation"
	Vec3 const  operator*(float uniformScale) const;						// vec3 * float
	Vec3 const  operator*(Vec3 const& vecToMultiply) const;					// vec3 * vec3
	Vec3 const  operator/(float inverseScale) const; 						// vec3 / float

	// Operators (self-mutating / non-const)
	void		operator+=(Vec3 const& vecToAdd);							// vec3 += vec3
	void		operator-=(Vec3 const& vecToSubtract);						// vec3 -= vec3
	void		operator*=(const float uniformScale);						// vec3 *= float
	void		operator/=(const float uniformDivisor);						// vec3 /= float
	void		operator=(Vec3 const& copyFrom);							// vec3 = vec3

	// Standalone "friend" functions that are conceptually, but not actually, part of Vec3::
	friend Vec3 const operator*(float uniformScale, Vec3 const& vecToScale);// float * vec3

	const static Vec3 MakeFromPolarRadians(float pitchRadians, float yawRadians, float length = 1.f);
	const static Vec3 MakeFromPolarDegrees(float pitchDegrees, float yawDegrees, float length = 1.f);

	// MP1-A02 - Accessors (const methods)
	float		GetLength() const;											// returns length of this vector
	float		GetLengthXY() const;										// returns square of length of this vector (avoids the sqrt() operation, so faster than GetLength())
	float		GetLengthSquared() const;									// returns square of length of this vector (avoids the sqrt() operation, so faster than GetLength())
	float		GetLengthXYSquared() const;									// returns square of length of this vector in the XY plane (avoids the sqrt() operation, so faster than GetLength())
	float		GetOrientationAboutZDegrees() const;						// returns orientation of this vector in the XY plane as degrees
	float		GetOrientationAboutZRadians() const;						// returns orientation of this vector in the XY plane as radians
	Vec3 const  GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const;	// returns a copy of this vector rotated by deltaDegrees about the Z axis
	Vec3 const  GetRotatedAboutZRadians(float rotationRadiansAboutZ) const;	// returns a copy of this vector rotated by deltaRadians about the Z axis
	Vec3 const  GetClamped(float maxLength) const;							// returns a copy of this vector, clamped to maxLength if necessary (does nothing if already shorter than maxLength)
	Vec3 const  GetNormalized() const;										// returns a copy of this vector with length=1 (same direction)

	bool SetFromText(char const* text);

public:
	static const Vec3 ZERO;
};
