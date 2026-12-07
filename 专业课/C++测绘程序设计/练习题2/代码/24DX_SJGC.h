#pragma once
#define PI 3.141592653

double DX_SJGC(double S, double a, double h_yq, double h_lj)
{
	double rad, h, dh;
	// 输入的角度转化为弧度
	rad = a * PI / 180.0;
	h = S * tan(rad);
	// 计算高差
	dh = h_yq + h - h_lj;
	return dh;
}