#pragma once

//-----------------------------------------------------------------------------------------------
class RandomNumberGenerator
{

public:
	RandomNumberGenerator();
public:
	int				RollRandomIntLessThan(int maxExclusive);							// [0..maxExclusive-1]
	int				RollRandomIntInRange(int minInclusive, int maxInclusive);			// [minInclusive..maxInclusive]
	float			RollRandomFloatZeroToOne();											// [0.0f..1.0f]
	float			RollRandomFloatInRange(float minInclusive, float maxInclusive);		// [minInclusive..maxInclusive]

private:
	unsigned int	m_seed = 0;
	int				m_position = 0;
};