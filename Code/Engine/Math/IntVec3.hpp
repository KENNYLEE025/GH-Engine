#pragma once

//-----------------------------------------------------------------------------------------------
struct IntVec3
{
	int x = 0;
	int y = 0;
	int z = 0;

public:
	IntVec3() {};
	IntVec3(const IntVec3& copyFrom);
	~IntVec3() {};
	explicit IntVec3(int initialX, int initialY, int initialZ);
	
	float	GetLength() const;
	int		GetTaxicabLength() const;
	int		GetLengthSquared() const;
	float	GetOrientationDegrees() const;
	float	GetOrientationRadians() const;
	IntVec3 GetRotatedBy90Degrees() const;
	IntVec3 GetRotatedByMinus90Degrees() const;

	void Rotate90Degrees();
	void RotateMinus90Degrees();

	bool SetFromText(char const* text);

	void	operator+=(const IntVec3 vecToAdd);
	void	operator=(const IntVec3& copyFrom);

	IntVec3 operator+(const IntVec3& intVecToAdd) const;
	IntVec3 operator-(const IntVec3& intVecToSubtract) const;
	IntVec3 operator*(const IntVec3& intVecToMultiply) const;

	bool operator==(IntVec3 const& compare) const;
	bool operator!=(IntVec3 const& compare) const;

public:
	static const IntVec3 ZERO;
};