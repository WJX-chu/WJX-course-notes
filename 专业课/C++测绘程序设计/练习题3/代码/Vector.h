#pragma once

class Vector
{
private:
	double x;
	double y;
	double z;
public:
	Vector(); //构造函数
	~Vector() {};
	Vector(double x,double y, double z);
	Vector operator +(Vector b); //重载加法
	Vector operator -(Vector b); //重载减法
	Vector operator *(Vector b); //重载叉乘
	Vector& operator =(const Vector& b); //赋值
	void print(); //向量输出
};