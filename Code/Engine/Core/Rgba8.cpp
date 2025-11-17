#include "Engine/Core/Rgba8.hpp"

#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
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
void Rgba8::SetFromText(char const* text)
{
	Strings stringWithoutCommas = SplitStringOnDelimiter(text, ',');
	if (stringWithoutCommas.size() == 3)
	{
		r = static_cast<unsigned char>(atof(stringWithoutCommas[0].c_str()));
		g = static_cast<unsigned char>(atof(stringWithoutCommas[1].c_str()));
		b = static_cast<unsigned char>(atof(stringWithoutCommas[2].c_str()));
		
	}
	else if (stringWithoutCommas.size() == 4)
	{
		r = static_cast<unsigned char>(atof(stringWithoutCommas[0].c_str()));
		g = static_cast<unsigned char>(atof(stringWithoutCommas[1].c_str()));
		b = static_cast<unsigned char>(atof(stringWithoutCommas[2].c_str()));
		a = static_cast<unsigned char>(atof(stringWithoutCommas[3].c_str()));
	}
	else
	{
		ERROR_AND_DIE("RGBA8 must have either 3 or 4 values");
	}
	
}	

//-----------------------------------------------------------------------------------------------
const Rgba8 Rgba8::RED		= Rgba8(255, 0, 0, 255);
const Rgba8 Rgba8::ORANGE	= Rgba8(255, 127, 0, 255);
const Rgba8 Rgba8::YELLOW	= Rgba8(255, 255, 0, 255);
const Rgba8 Rgba8::GREEN	= Rgba8(0, 255, 0, 255);
const Rgba8 Rgba8::CYAN		= Rgba8(0, 255, 255, 255);
const Rgba8 Rgba8::BLUE		= Rgba8(0, 0, 255, 255);
const Rgba8 Rgba8::PURPLE	= Rgba8(128, 0, 128, 255);
const Rgba8 Rgba8::MAGENTA	= Rgba8(255, 0, 255, 255);
const Rgba8 Rgba8::GRAY		= Rgba8(127, 127, 127, 255);
const Rgba8 Rgba8::WHITE	= Rgba8(255, 255, 255, 255);
const Rgba8 Rgba8::BLACK	= Rgba8(0, 0, 0, 255);
const Rgba8 Rgba8::BROWN	= Rgba8(139, 69, 19, 255);