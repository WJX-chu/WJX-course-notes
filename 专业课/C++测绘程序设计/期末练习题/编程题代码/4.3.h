#pragma once
#include <iostream>
#include "Mat.h"
using namespace std;
Mat CAL(Mat a,Mat b,Mat c)
{
	if (a.getRows() != b.getRows() || a.getCols() != b.getCols())//行列均相等
		return Mat(0, 0);
	Mat m = a + b;

	if (m.getCols() != m.getRows())//方阵
		return Mat(0, 0);
	Mat minv = m.inverse();

	if (!minv.isValid())//逆阵是否有效
		return Mat(0, 0);

	if (minv.getCols() != c.getRows())//前列等于后行
		return Mat(0, 0);
	return minv * c;
}