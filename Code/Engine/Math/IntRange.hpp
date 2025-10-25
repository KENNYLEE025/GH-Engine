#pragma once

class IntRange
{
public:
	int m_min = 0;
	int m_max = 0;

public:

public:
	IntRange();
	IntRange(int min, int max);
	~IntRange();

	bool IsOnRange(int number);
	bool IsOverlappingWith(int intMin, int intMax);

	bool operator==(int const& compare) const;
	bool operator!=(int const& compare) const;
	void operator=(int const& assignment);

public:
	static const IntRange ZERO;
	static const IntRange ONE;
	static const IntRange ZERO_TO_ONE;
};