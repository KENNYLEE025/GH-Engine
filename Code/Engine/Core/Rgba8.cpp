#include "Engine/Core/Rgba8.hpp"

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