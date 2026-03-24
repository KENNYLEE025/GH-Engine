#pragma once

//-----------------------------------------------------------------------------------------------
class FloatRange
{
public:

	float m_min = 0.f;
	float m_max = 0.f;

public:
	FloatRange();
	FloatRange(float min, float max);
	~FloatRange();

	bool IsOnRange(float number);
	bool IsOverlappingWith(float floatMin, float floatMax);

	bool operator==(float const& compare) const;
	bool operator!=(float const& compare) const;
	void operator=(float const& assignment);
	
	bool SetFromText(char const* text);

public:
	static const FloatRange ZERO;
	static const FloatRange ONE;
	static const FloatRange ZERO_TO_ONE;
};