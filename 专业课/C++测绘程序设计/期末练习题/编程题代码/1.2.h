#pragma once
#include <iostream>
using namespace std;
class CFX
{
private:
	double length;
	double width;
public:
	CFX(double a=0, double b=0);
	double C();
	double S();
};

CFX::CFX(double a, double b)
{
	length = a;
	width = b;
}

double CFX::C()
{
	return 2 * (length + width);
}

double CFX::S()
{
	return length * width;
}