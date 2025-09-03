#pragma once

struct Rgba8
{

public:
	unsigned char r = 255;
	unsigned char g = 255;
	unsigned char b = 255;
	unsigned char a = 255;

public:
	~Rgba8() {}
	Rgba8() {}
	Rgba8(Rgba8 const& copyFrom);
	explicit Rgba8(unsigned char redByte, unsigned char greenByte, unsigned char blueByte, unsigned char alphaByte);

};