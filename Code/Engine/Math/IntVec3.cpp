#include "Engine/Math/IntVec3.hpp"

#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
constexpr float PI = 3.14159265359f;

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3(const IntVec3& copyFrom)
	: x(copyFrom.x)
	, y(copyFrom.y)
	, z(copyFrom.z)
{
}

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3(int initialX, int initialY, int initialZ)
	: x(initialX)
	, y(initialY)
	, z(initialZ)
{
}

//-----------------------------------------------------------------------------------------------
float IntVec3::GetLength() const
{
	return sqrtf((float)(x * x + y * y + z * z));
}

//-----------------------------------------------------------------------------------------------
int IntVec3::GetLengthSquared() const
{
	return (x * x + y * y + z * z);
}

//-----------------------------------------------------------------------------------------------
int IntVec3::GetTaxicabLength() const
{
	return abs(x) + abs(y);
}

//-----------------------------------------------------------------------------------------------
bool IntVec3::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 3)
	{
		x = static_cast<int>(atoi(stringWithoutCommas[0].c_str()));
		y = static_cast<int>(atoi(stringWithoutCommas[1].c_str()));
		z = static_cast<int>(atoi(stringWithoutCommas[2].c_str()));
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
void IntVec3::operator+=(const IntVec3 vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}

//-----------------------------------------------------------------------------------------------
IntVec3 IntVec3::operator+(const IntVec3& intVecToAdd) const
{
	return IntVec3(x + intVecToAdd.x, y + intVecToAdd.y, z + intVecToAdd.z);
}

//-----------------------------------------------------------------------------------------------
IntVec3 IntVec3::operator-(const IntVec3& intVecToSubtract) const
{
	return IntVec3(x - intVecToSubtract.x, y - intVecToSubtract.y, z - intVecToSubtract.z);
}

//-----------------------------------------------------------------------------------------------
IntVec3 IntVec3::operator*(const IntVec3& intVecToMultiply) const
{
	return IntVec3(x * intVecToMultiply.x, y * intVecToMultiply.y, z * intVecToMultiply.z);
}

//-----------------------------------------------------------------------------------------------
void IntVec3::operator=(const IntVec3& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

//-----------------------------------------------------------------------------------------------
bool IntVec3::operator==(IntVec3 const& compare) const
{
	return x == compare.x && y == compare.y && z == compare.z;
}

//-----------------------------------------------------------------------------------------------
bool IntVec3::operator!=(IntVec3 const& compare) const
{
	return x != compare.x || y != compare.y || z != compare.z;
}

//-----------------------------------------------------------------------------------------------
const IntVec3 IntVec3::ZERO = IntVec3(0, 0, 0);