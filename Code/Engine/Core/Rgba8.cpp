#include "Engine/Core/Rgba8.hpp"

#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
Rgba8::Rgba8(Rgba8 const& copyFrom)
	: r(copyFrom.r)
	, g(copyFrom.g)
	, b(copyFrom.b)
	, a(copyFrom.a)
{
}

//-----------------------------------------------------------------------------------------------
Rgba8::Rgba8(unsigned char redByte, unsigned char greenByte, unsigned char blueByte, unsigned char alphaByte)
	: r(redByte)
	, g(greenByte)
	, b(blueByte)
	, a(alphaByte)
{
}

//-----------------------------------------------------------------------------------------------
Rgba8 Rgba8::Interpolate(Rgba8 start, Rgba8 end, float fractionOfEnd)
{
	float red = ::Interpolate(NormalizeByte(start.r), NormalizeByte(end.r), fractionOfEnd);
	float green = ::Interpolate(NormalizeByte(start.g), NormalizeByte(end.g), fractionOfEnd);
	float blue = ::Interpolate(NormalizeByte(start.b), NormalizeByte(end.b), fractionOfEnd);
	float alpha = ::Interpolate(NormalizeByte(start.a), NormalizeByte(end.a), fractionOfEnd);
	return Rgba8(DenormalizeByte(red), DenormalizeByte(green), DenormalizeByte(blue), DenormalizeByte(alpha));
}

//-----------------------------------------------------------------------------------------------
bool Rgba8::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 3)
	{
		r = static_cast<unsigned char>(atof(stringWithoutCommas[0].c_str()));
		g = static_cast<unsigned char>(atof(stringWithoutCommas[1].c_str()));
		b = static_cast<unsigned char>(atof(stringWithoutCommas[2].c_str()));
		return true;
	}
	if (stringWithoutCommas.size() == 4)
	{
		r = static_cast<unsigned char>(atof(stringWithoutCommas[0].c_str()));
		g = static_cast<unsigned char>(atof(stringWithoutCommas[1].c_str()));
		b = static_cast<unsigned char>(atof(stringWithoutCommas[2].c_str()));
		a = static_cast<unsigned char>(atof(stringWithoutCommas[3].c_str()));
		return true;
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
bool Rgba8::operator==(Rgba8 const& compare)
{
	return compare.r == r && compare.g == g && compare.b == b && compare.a == a;
}

//-----------------------------------------------------------------------------------------------
bool Rgba8::operator==(Rgba8 const& compare) const
{
	return compare.r == r && compare.g == g && compare.b == b && compare.a == a;
}

//-----------------------------------------------------------------------------------------------
bool Rgba8::operator!=(Rgba8 const& compare) const
{
	return compare.r != r || compare.g != g || compare.b != b || compare.a != a;
}

//-----------------------------------------------------------------------------------------------
Rgba8 Rgba8::InvertColor() const
{
	unsigned char const invertedR = 255 - r;
	unsigned char const invertedG = 255 - g;
	unsigned char const invertedB = 255 - b;
	return Rgba8(invertedR, invertedG, invertedB, a);
}

//-----------------------------------------------------------------------------------------------
void Rgba8::GetAsFloats(float* colorAsFloats) const
{
	float const floatR = static_cast<float>(r) / 255.f;
	float const floatG = static_cast<float>(g) / 255.f;
	float const floatB = static_cast<float>(b) / 255.f;
	float const floatA = static_cast<float>(a) / 255.f;

	colorAsFloats[0] = floatR;
	colorAsFloats[1] = floatG;
	colorAsFloats[2] = floatB;
	colorAsFloats[3] = floatA;
}

//-----------------------------------------------------------------------------------------------
Vec4 Rgba8::GetAsVec4() const
{
	float const floatR = static_cast<float>(r) / 255.f;
	float const floatG = static_cast<float>(g) / 255.f;
	float const floatB = static_cast<float>(b) / 255.f;
	float const floatA = static_cast<float>(a) / 255.f;
	return Vec4(floatR, floatG, floatB, floatA);
}

//-----------------------------------------------------------------------------------------------
Rgba8 Rgba8::ConvertColor_Vec4ToRGBA(Vec4 colorVector) const
{
	unsigned char color_r = static_cast<unsigned char>(colorVector.x * 255.f);
	unsigned char color_g = static_cast<unsigned char>(colorVector.y * 255.f);
	unsigned char color_b = static_cast<unsigned char>(colorVector.z * 255.f);
	unsigned char color_a = static_cast<unsigned char>(colorVector.w * 255.f);
	return Rgba8(color_r, color_g, color_b, color_a);
}

//-----------------------------------------------------------------------------------------------
Rgba8 Rgba8::GetMultiplicativeBlend(Rgba8 colorA, Rgba8 colorB)
{
	unsigned char color_r = (colorA.r * colorB.r) / 255;
	unsigned char color_g = (colorA.g * colorB.g) / 255;
	unsigned char color_b = (colorA.b * colorB.b) / 255;
	unsigned char color_a = (colorA.a * colorB.a) / 255;

	return Rgba8(color_r, color_g, color_b, color_a);
}

//-----------------------------------------------------------------------------------------------
const Rgba8 Rgba8::DARK_RED	= Rgba8(127, 0, 0, 255);
const Rgba8 Rgba8::RED		= Rgba8(255, 0, 0, 255);
const Rgba8 Rgba8::ORANGE	= Rgba8(255, 127, 0, 255);
const Rgba8 Rgba8::YELLOW	= Rgba8(255, 255, 0, 255);
const Rgba8 Rgba8::GREEN	= Rgba8(0, 127, 0, 255);
const Rgba8 Rgba8::LIME		= Rgba8(0, 255, 0, 255);
const Rgba8 Rgba8::CYAN		= Rgba8(0, 255, 255, 255);
const Rgba8 Rgba8::TEAL		= Rgba8(0, 128, 128, 255);
const Rgba8 Rgba8::BLUE		= Rgba8(0, 0, 255, 255);
const Rgba8 Rgba8::PURPLE	= Rgba8(128, 0, 128, 255);
const Rgba8 Rgba8::MAGENTA	= Rgba8(255, 0, 255, 255);
const Rgba8 Rgba8::GRAY		= Rgba8(127, 127, 127, 255);
const Rgba8 Rgba8::WHITE	= Rgba8(255, 255, 255, 255);
const Rgba8 Rgba8::BLACK	= Rgba8(0, 0, 0, 255);
const Rgba8 Rgba8::BROWN	= Rgba8(139, 69, 19, 255);