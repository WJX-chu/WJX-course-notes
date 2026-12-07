#include "YZTRQ.h"
#include <iostream>
using namespace std;

//构造函数
YZTRQ::YZTRQ() :YZT()
{
	radius = 0;
	height = 0;
	thick = 0;
}

YZTRQ::YZTRQ(double r, double h, double d) :YZT(r, h)
{
	radius = r;
	height = h;
	thick = d;
}

//材料体积
double YZTRQ::CLTJ()
{
	double r_in = radius - 2 * thick;
	double h_in = height - 2 * thick;
	YZT yzt(radius, height), yzt_in(r_in, h_in);
	return yzt.TJ() - yzt_in.TJ();

}

//内部体积
double YZTRQ::NBTJ()
{
	double r_in = radius - 2 * thick;
	double h_in = height - 2 * thick;
	YZT yzt_in(r_in, h_in);
	return yzt_in.TJ();
}

//输出函数
void YZTRQ::print()
{
	cout << "所用材料体积:" << CLTJ() << endl;
	cout << "内部空间体积:" << NBTJ() << endl;
	cout << endl;
}