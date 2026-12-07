#pragma once
#include <iostream>
#include <cmath>
#include "Angle.h"
using namespace std;
double Triangle_H(double dist,
	Angle shujiao1, double i1, double v1,
	Angle shujiao2, double i2, double v2)
{
	Angle a1, a2;
	a1.setAngleDegree(shujiao1);
	a2.setAngleDegree(shujiao2);
	double h1 = i1 - v1 + dist * tan(a1);
	double h2 = i2 - v2 + dist * tan(a2);
	double dh = fabs(h1 + h2);
	double limit = 0.04 * sqrt(dist / 1000.0);
	if (dh >= limit)
		return 10E+20;
	else
		return (h1 - h2) / 2.0;
}