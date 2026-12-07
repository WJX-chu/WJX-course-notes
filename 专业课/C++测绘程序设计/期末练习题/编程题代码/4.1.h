#pragma once
#include <iostream>
using namespace std;
class CFT
{
private:
	double a;
	double b;
	double h;
public:
	CFT(double leghth = 0, double width = 0,double height=0);
	double BMJ();
	double TJ();
};
CFT::CFT(double length, double width, double height)
{
	a = length;
	b = width;
	h = height;
}
double CFT::BMJ()
{
	return 2 * (a * b + a * h + b * h);
}
double CFT::TJ()
{
	return a * b * h;
}
class ZFT:public CFT
{
public:
	ZFT(double side);
};
ZFT::ZFT(double side) :CFT(side, side, side){}