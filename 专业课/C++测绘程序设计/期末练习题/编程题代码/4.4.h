#pragma once
#include <iostream>
#include <cmath>
using namespace std;
struct Point
{
	double x;
	double y;
};

class DBX
{
private:
	int n;//边数
	Point* A;//顶点动态数组
public:
	~DBX();
	void set();
	double C();//周长
};

DBX::~DBX()
{
	delete[]A;
}

void DBX::set()
{
	cout << "输入多边形边数:";
	cin >> n;
	A = new Point[n];
	for (int i = 0; i < n; i++)
	{
		cout << "输入第" << i + 1 << "个点的坐标(x,y):";
		cin >> A[i].x >> A[i].y;
	}
}

double DBX::C()
{
	double dx, dy;
	double l = 0;
	for (int i = 1; i < n; i++)
	{
		dx = A[i].x - A[i - 1].x;
		dy = A[i].y - A[i - 1].y;
		l += sqrt(dx * dx + dy * dy);
	}
	dx = A[n-1].x - A[0].x;
	dy = A[n-1].y - A[0].y;
	l += sqrt(dx * dx + dy * dy);
	return l;
}