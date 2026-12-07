#include "RandArrGenerator.h"
using namespace std;

int RandArrGenerator::genRandomArray(int* pArray)
{
	auto mySeed = chrono::system_clock::now().time_since_epoch().count();
	default_random_engine generator;
	generator.seed(static_cast<unsigned int>(mySeed));
	uniform_int_distribution<int> distribution(lo, hi);
	for (size_t i = 0; i < n; i++)
		pArray[i] = distribution(generator);
	return n;
}
