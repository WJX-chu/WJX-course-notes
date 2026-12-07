#include "Vector.h"
#include <iostream>
#include <iomanip>
using namespace std;

//构造函数
Vector::Vector()
{
	x = 0;
	y = 0;
	z = 0;
}

Vector::Vector(double X, double Y, double Z)
{
	x = X;
	y = Y;
	z = Z;
}

//重载加法
Vector Vector::operator +(Vector b)
{
	Vector c;
	c.x = this->x + b.x;
	c.y = this->y + b.y;
	c.z = this->z + b.z;
	return c;
}

//重载减法
Vector Vector::operator -(Vector b)
{
	Vector c;
	c.x = this->x - b.x;
	c.y = this->y - b.y;
	c.z = this->z - b.z;
	return c;
}

//重载叉乘
Vector Vector::operator *(Vector b)
{
	Vector c;
	c.x = this->y * b.z - this->z * b.y;
	c.y = this->z * b.x - this->x * b.z;
	c.z = this->x * b.y - this->y * b.x;
	return c;
}

//赋值
Vector& Vector::operator =(const Vector& b)
{
	x = b.x;
	y = b.y;
	z = b.z;
	return *this;
}

void Vector::print()
{
	cout << fixed << setprecision(2);  //保留两位小数
	cout << "(" << x << "," << y << "," << z << ")" << endl;
}