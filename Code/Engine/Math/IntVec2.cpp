#include "Engine/Math/IntVec2.hpp"

#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
constexpr float PI = 3.14159265359f;

//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2(const IntVec2& copyFrom)
	: x(copyFrom.x)
	, y(copyFrom.y)
{
}

//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2(int initialX, int initialY)
	: x(initialX)
	, y(initialY)
{
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetLength() const
{
	return sqrtf((float)(x * x + y * y));
}

//-----------------------------------------------------------------------------------------------
int IntVec2::GetLengthSquared() const
{
	return (x * x + y * y);
}

//-----------------------------------------------------------------------------------------------
int IntVec2::GetTaxicabLength() const
{
	return abs(x) + abs(y);
}

//-----------------------------------------------------------------------------------------------
IntVec2 IntVec2::GetRotatedBy90Degrees() const
{
	return IntVec2(-y, x);
}

//-----------------------------------------------------------------------------------------------
IntVec2 IntVec2::GetRotatedByMinus90Degrees() const
{
	return IntVec2(y, -x);
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetOrientationDegrees() const
{
	return atan2f((float)y, (float)x) * (180.f / PI);
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetOrientationRadians() const
{
	return atan2f((float)y, (float)x);
}

//-----------------------------------------------------------------------------------------------
void IntVec2::Rotate90Degrees()
{
	int tempX = x;
	x = -y;
	y = tempX;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::RotateMinus90Degrees()
{
	int tempX = x;
	x = y;
	y = -tempX;
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 2)
	{
		x = static_cast<int>(atoi(stringWithoutCommas[0].c_str()));
		y = static_cast<int>(atoi(stringWithoutCommas[1].c_str()));
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator+=(const IntVec2 vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}

//-----------------------------------------------------------------------------------------------
IntVec2 IntVec2::operator+(const IntVec2& intVecToAdd) const
{
	return IntVec2(x + intVecToAdd.x, y + intVecToAdd.y);
}

//-----------------------------------------------------------------------------------------------
IntVec2 IntVec2::operator-(const IntVec2& intVecToSubtract) const
{
	return IntVec2(x - intVecToSubtract.x, y - intVecToSubtract.y);
}

//-----------------------------------------------------------------------------------------------
IntVec2 IntVec2::operator*(const IntVec2& intVecToSubtract) const
{
	return IntVec2(x * intVecToSubtract.x, y * intVecToSubtract.y);
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator=(const IntVec2& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator==(IntVec2 const& compare) const
{
	return x == compare.x && y == compare.y;
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator!=(IntVec2 const& compare) const
{
	return x != compare.x || y != compare.y;
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator<(IntVec2 const& compare) const
{
	if (x != compare.x)	return x < compare.x;
	return y < compare.y;
}

//-----------------------------------------------------------------------------------------------
const IntVec2 IntVec2::ZERO = IntVec2(0, 0);