#pragma once
#include <iostream>
using namespace std;
#define PI 3.141592653
class YZT
{
private:
	double r;//°ë¾¶
	double h;//¸ß
public:
	YZT(double radius = 0, double height = 0);
	double BMJ();
	double TJ();
};

YZT::YZT(double radius, double height)
{
	r = radius;
	h = height;
}

double YZT::BMJ()
{
	return 2 * PI * r * (r + h);
}

double YZT::TJ()
{
	return PI * r * r * h;
}