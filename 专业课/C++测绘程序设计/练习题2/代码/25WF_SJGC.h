#pragma once
#include "24DX_SJGC.h"

double WF_SJGC(double h1, double D, 
	// 往测数据
	double a_w, double yq_w, double lj_w,
	// 返测数据
	double a_f, double yq_f, double lj_f)
{
	// 往返高差计算
	double dh_w, dh_f;
	dh_w = DX_SJGC(D, a_w, yq_w, lj_w);
	dh_f = DX_SJGC(D, a_f, yq_f, lj_f);
	// 较差与限差比较
	double tol, dh_wf;
	tol = 40.0 * sqrt(D / 1000.0) / 1000.0;
	dh_wf = fabs(dh_w + dh_f);
	if (dh_wf > tol)
		return -1 * powf(10, 8);
	else
		return h1 + (dh_w - dh_f) / 2;
}