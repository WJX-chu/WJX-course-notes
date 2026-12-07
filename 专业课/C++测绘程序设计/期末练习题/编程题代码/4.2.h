#pragma once
#include <iostream>
#include <cmath>
#include "Angle.h"
using namespace std;
void ZS(double l, Angle A)
{
	Angle a;
	a.setAngleDegree(A);
	double dx, dy;
	dx = l * cos(a);
	dy = l * sin(a);
	cout << "dx=" << dx << endl;
	cout << "dy=" << dy << endl;
}

void ZS(double l, Angle A,double &dx,double &dy)
{
	Angle a;
	a.setAngleDegree(A);
	dx = l * cos(a);
	dy = l * sin(a);
}