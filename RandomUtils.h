#pragma once

#include <algorithm>
#include <random>
#include <vector>

class RandomUtils {
public:
	static void setSeed(unsigned seed) { rng.seed(seed); }
	static int getInt(int min, int max);
	static double getDouble(double min, double max);

	template <class T> static void shuffleVector(std::vector<T>& vec)
	{
		std::shuffle(vec.begin(), vec.end(), rng);
	}

private:
	static std::mt19937 rng;
};
