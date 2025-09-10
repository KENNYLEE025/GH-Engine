#include "RandomNumberGenerator.hpp"
#include <cstdlib>
#include <ctime>

RandomNumberGenerator::RandomNumberGenerator()
{
	unsigned int seed = static_cast<unsigned int>(time(nullptr));
	srand(seed);
	m_seed = seed;
	m_position = 0;
}

int RandomNumberGenerator::RollRandomIntLessThan(int maxExclusive)
{
	return rand() % maxExclusive;
}

int RandomNumberGenerator::RollRandomIntInRange(int minInclusive, int maxInclusive)
{
	return rand() % (maxInclusive - minInclusive + 1) + minInclusive;
}

float RandomNumberGenerator::RollRandomFloatZeroToOne()
{
	return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

float RandomNumberGenerator::RollRandomFloatInRange(float minInclusive, float maxInclusive)
{
	return RollRandomFloatZeroToOne() * (maxInclusive - minInclusive) + minInclusive;
}

