#pragma once

//-----------------------------------------------------------------------------------------------
struct IntVec2
{
	int x = 0;
	int y = 0;

public:
	IntVec2() {};
	IntVec2(const IntVec2& copyFrom);
	~IntVec2() {};
	explicit IntVec2(int initialX, int initialY);
	
	float	GetLength() const;
	int		GetTaxicabLength() const;
	int		GetLengthSquared() const;
	float	GetOrientationDegrees() const;
	float	GetOrientationRadians() const;
	IntVec2 GetRotatedBy90Degrees() const;
	IntVec2 GetRotatedByMinus90Degrees() const;

	void Rotate90Degrees();
	void RotateMinus90Degrees();

	bool SetFromText(char const* text);

	void	operator+=(const IntVec2 vecToAdd);
	void	operator=(const IntVec2& copyFrom);

	IntVec2 operator+(const IntVec2& intVecToAdd) const;
	IntVec2 operator-(const IntVec2& intVecToSubtract) const;
	IntVec2 operator*(const IntVec2& intVecToMultiply) const;

	bool operator==(IntVec2 const& compare) const;
	bool operator!=(IntVec2 const& compare) const;
	bool operator<(IntVec2 const& compare) const;

public:
	static const IntVec2 ZERO;
};