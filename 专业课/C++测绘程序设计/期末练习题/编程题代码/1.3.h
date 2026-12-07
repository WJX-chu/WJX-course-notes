#pragma once
#include <iostream>
using namespace std;
class box
{
private:
	double x;
	double y;
	double z;
	double hd;
public:
	void setbox(double length, double width, double height, double thick);
	double RJ();
	double BMJ();
};

void box::setbox(double length, double width, double height, double thick)
{
	x = length;
	y = width;
	z = height;
	hd = thick;
}

double box::RJ()
{
	return (x - 2 * hd) * (y - 2 * hd) * (z - hd);
}

double box::BMJ()
{
	return (x * y + x * z + y * z) * 2;
}