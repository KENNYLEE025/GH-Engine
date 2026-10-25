#pragma once

#include "Engine/Math/Vec4.hpp"
//-----------------------------------------------------------------------------------------------
struct Rgba8
{
public:

public:
	unsigned char r = 255;
	unsigned char g = 255;
	unsigned char b = 255;
	unsigned char a = 255;

public:
	~Rgba8() {}
	Rgba8() {}
	Rgba8(Rgba8 const& copyFrom);
	explicit Rgba8(unsigned char redByte, unsigned char greenByte, unsigned char blueByte, unsigned char alphaByte = 255);

	Rgba8		Interpolate(Rgba8 start, Rgba8 end, float fractionOfEnd);
	bool		SetFromText(char const* text);

	Rgba8		InvertColor() const;

	void		GetAsFloats(float* colorAsFloats) const;
	Vec4		GetAsVec4() const;

	Rgba8		ConvertColor_Vec4ToRGBA(Vec4 color) const;
	Rgba8		GetMultiplicativeBlend(Rgba8 colorA, Rgba8 colorB);

	bool operator==(Rgba8 const& compare);
	bool operator==(Rgba8 const& compare) const;
	bool operator!=(Rgba8 const& compare) const;

public:
	static const Rgba8 DARK_RED;
	static const Rgba8 RED;
	static const Rgba8 ORANGE;
	static const Rgba8 YELLOW;
	static const Rgba8 GREEN;
	static const Rgba8 LIME;
	static const Rgba8 CYAN;
	static const Rgba8 TEAL;
	static const Rgba8 BLUE;
	static const Rgba8 PURPLE;
	static const Rgba8 MAGENTA;
	static const Rgba8 GRAY;
	static const Rgba8 WHITE;
	static const Rgba8 BLACK;
	static const Rgba8 BROWN;
};