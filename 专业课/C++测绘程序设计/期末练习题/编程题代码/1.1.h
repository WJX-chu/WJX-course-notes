#pragma once
#include <iostream>
using namespace std;
class add
{
private:
	int n;//数量
	double* A;
	double sum;//求和
	int negN;//负数个数
public:
	void input();
	void calculate();
	void output();
	~add();
};

void add::input()
{
	cout << "输入数字的数量:";
	cin >> n;
	A = new double[n];
	cout << "输入" <<n<<"个数:";
	for (int i = 0; i < n; i++)
		cin >> A[i];
}

void add::calculate()
{
	sum = 0;
	negN = 0;
	for (int i = 0; i < n; i++)
	{
		if (A[i] > 0)
			sum += A[i];
		else if (A[i] < 0)
			negN += 1;
	}
}

void add::output()
{
	cout << "正数求和结果为:" << sum << endl;
	cout << "负数个数为:" << negN << endl;
}

add::~add()
{
	delete[]A;
}