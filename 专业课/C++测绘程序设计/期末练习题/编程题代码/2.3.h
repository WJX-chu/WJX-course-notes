#pragma once
#include <iostream>
#include "Angle.h"
using namespace std;
class JDBHC
{
private:
	int n;//边数
	Angle* A;//各内角
public:
	void input();//闭合差计算
	void calculate();//闭合差改正
	~JDBHC();
};

void JDBHC::input()
{
	cout << "多边形边数:";
	cin >> n;
	A = new Angle[n];
	for (int i = 0; i < n; i++)
	{
		cout << "第" << i + 1 << "个内角为:";
		cin >> A[i];
	}
}

void JDBHC::calculate()
{
	double sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += A[i];
	}
	double rad = sum - (n - 2) * PI;
	double s = rad * 180.0 / PI * 3600;
	cout << "闭合差为:" << s << " 秒" << endl;
	for (int i = 0; i < n; i++)
	{
		A[i] = A[i] - rad / n;
		cout << "第" << i + 1 << "个内角改正值为:" << A[i] << endl;
	}
}

JDBHC::~JDBHC()
{
	delete[]A;
}