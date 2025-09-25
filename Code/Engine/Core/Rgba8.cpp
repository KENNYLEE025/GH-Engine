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