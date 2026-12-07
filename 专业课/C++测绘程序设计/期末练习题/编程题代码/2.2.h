#pragma once
#include <iostream>
using namespace std;
double max(double a, double b)
{
	if (a >= b)
		return a;
	else
		return b;
}

double max(double a, double b, double c)
{
	double t;
	if (a >= b)
		t = a;
	else
		t = b;
	if (t >= c)
		return t;
	else
		return c;
}