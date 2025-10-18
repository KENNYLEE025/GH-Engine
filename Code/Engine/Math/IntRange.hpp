#pragma once

class IntRange
{
public:
	int m_min = 0;
	int m_max = 0;

public:
	IntRange();
	IntRange(int min, int max);
	~IntRange();

	bool IsOnRange(int number);
	bool IsOverlappingWith(int intMin, int intMax);
};