#include "RandomUtils.h"

std::mt19937 RandomUtils::rng(std::random_device{}());

int RandomUtils::getInt(int min, int max)
{
	std::uniform_int_distribution<int> dist(min, max);
	return dist(rng);
}

double RandomUtils::getDouble(double min, double max)
{
	std::uniform_real_distribution<double> dist(min, max);
	return dist(rng);
}
