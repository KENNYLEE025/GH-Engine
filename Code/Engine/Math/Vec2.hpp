#pragma once

//-----------------------------------------------------------------------------------------------
struct Vec2
{
public: // NOTE: this is one of the few cases where we break both the "m_" naming rule AND the avoid-public-members rule
	float x = 0.f;
	float y = 0.f;

public:
	// Construction/Destruction
	~Vec2() {}												// destructor (do nothing)
	Vec2() {}												// default constructor (do nothing)
	Vec2( Vec2 const& copyFrom );							// copy constructor (from another vec2)
	explicit Vec2( float initialX, float initialY );		// explicit constructor (from x, y)

	// Static methods (creation functions)
	static Vec2 const	MakeFromPolarRadians(float angleRadians, float length = 1.f);	// angle in radians
	static Vec2 const	MakeFromPolarDegrees(float angleDegrees, float length = 1.f);	// angle in degrees

	// Accessors (const methods)
	float		GetLength() const;									// returns length of this vector
	float		GetLengthSquared() const;							// returns square of length of this vector (avoids the sqrt() operation, so faster than GetLength())
	float		GetOrientationDegrees() const;						// returns orientation of this vector as degrees
	float		GetOrientationRadians() const;						// returns orientation of this vector as radians
	Vec2 const	GetRotated90Degrees() const;						// returns a copy of this vector rotated +90 degrees
	Vec2 const	GetRotatedMinus90Degrees() const;					// returns a copy of this vector rotated -90 degrees
	Vec2 const	GetRotatedByDegrees(float deltaDegrees) const;		// returns a copy of this vector rotated by deltaDegrees
	Vec2 const	GetRotatedByRadians(float deltaRadians) const;		// returns a copy of this vector rotated by deltaRadians
	Vec2 const	GetNormalized() const;								// returns a copy of this vector with length=1 (same direction)
	Vec2 const	GetClamped(float maxLength) const;					// returns a copy of this vector, clamped to maxLength if necessary (does nothing if already shorter than maxLength)

	// Mutators (non-const methods)
	void		SetOrientationDegrees(float newOrientationDegrees);				// sets this vector's orientation to newOrientationDegrees, keeping same length
	void		SetOrientationRadians(float newOrientationRadians);				// sets this vector's orientation to newOrientationRadians, keeping same length
	void        SetPolarDegrees(float orientationDegrees, float length = 1.f);	// sets this vector's orientation and length
	void        SetPolarRadians(float orientationRadians, float length = 1.f);	// sets this vector's orientation and length
	void		Rotate90Degrees();												// rotates this vector +90 degrees
	void		RotateMinus90Degrees();											// rotates this vector -90 degrees
	void		RotateByDegrees(float deltaDegrees);							// rotates this vector by deltaDegrees
	void		RotateByRadians(float deltaRadians);							// rotates this vector by deltaRadians
	void		SetLength(float newLength);										// sets this vector's length to newLength, keeping same orientation
	void		ClampLength(float maxLength);									// clamps this vector's length to maxLength if necessary (does nothing if already shorter than maxLength)
	void		Normalize();													// makes this vector have length=1 (same direction), does nothing if length is zero
	float		NormalizeAndGetPreviousLength();								// makes this vector have length=1 (same direction), returns old length, does nothing if length is zero (returns 0.0f)

	// Operators (const)
	bool		operator==( Vec2 const& compare ) const;		// vec2 == vec2
	bool		operator!=( Vec2 const& compare ) const;		// vec2 != vec2
	Vec2 const	operator+( Vec2 const& vecToAdd ) const;		// vec2 + vec2
	Vec2 const	operator-( Vec2 const& vecToSubtract ) const;	// vec2 - vec2
	Vec2 const	operator-() const;								// -vec2, i.e. "unary negation"
	Vec2 const	operator*( float uniformScale ) const;			// vec2 * float
	Vec2 const	operator*( Vec2 const& vecToMultiply ) const;	// vec2 * vec2
	Vec2 const	operator/( float inverseScale ) const;			// vec2 / float

	// Operators (self-mutating / non-const)
	void		operator+=( Vec2 const& vecToAdd );				// vec2 += vec2
	void		operator-=( Vec2 const& vecToSubtract );		// vec2 -= vec2
	void		operator*=( const float uniformScale );			// vec2 *= float
	void		operator/=( const float uniformDivisor );		// vec2 /= float
	void		operator=( Vec2 const& copyFrom );				// vec2 = vec2

	// Reflection Utilities
	Vec2 const	GetReflected(Vec2 const& normalOfSurfaceToReflectOff) const;
	void		Reflect(Vec2 const& normalOfSurfaceToReflectOff);

	// Set From Text
	bool		SetFromText(char const* text);

	// Standalone "friend" functions that are conceptually, but not actually, part of Vec2::
	friend		Vec2 const operator*( float uniformScale, Vec2 const& vecToScale );	// float * vec2

	static const Vec2 ZERO;
};