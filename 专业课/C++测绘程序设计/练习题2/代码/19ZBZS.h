#pragma once
#define PI 3.141592653

void CL_ZHS(double D, double a, double& dx, double& dy)
{
	double rad;
	rad = a * PI / 180.0;
	dx = D * sin(rad);
	dy = D * cos(rad);
}