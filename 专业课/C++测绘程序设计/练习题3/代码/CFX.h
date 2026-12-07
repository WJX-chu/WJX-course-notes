#pragma once

class CFX
{
private:
	double a; //长
	double b; //宽
public:
	CFX(); //构造函数
	CFX(double a, double b);
	double C(); //周长
	double S(); //面积
	void print(); //输出函数
};