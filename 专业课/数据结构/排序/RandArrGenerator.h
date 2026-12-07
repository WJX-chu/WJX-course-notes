#include <random>
#include <chrono>


class RandArrGenerator
{
private:
	int lo;
	int hi;
	int n;
public:
	RandArrGenerator(int low,int high,int count):lo(low),hi(high),n(count){}
public:
	int genRandomArray(int* pArray);
};

