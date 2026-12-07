#pragma once
#include "17DFM_HD.h"
#define PI 3.141592653

double Afa(double dx, double dy)
{
	double a, ang, a_deg;
	// 转换为角度
	a = fabs(atan(dy / dx));
	//方位角计算
	if (dx == 0)
		ang = 0;
	// 第一象限
	else if (dx > 0 && dy > 0)
		ang = PI / 2 - a;
	// 第二象限
	else if (dx > 0 && dy < 0)
		ang = PI / 2 + a;
	// 第三象限
	else if (dx < 0 && dy < 0)
		ang = 3 * PI / 2 - a;
	// 第四象限
	else if (dx < 0 && dy > 0)
		ang = 3 * PI / 2 + a;
	a_deg = HD_DFM(ang);
	return a_deg;
}