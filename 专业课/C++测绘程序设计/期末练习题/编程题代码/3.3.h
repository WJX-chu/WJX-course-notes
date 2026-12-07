#pragma once
#include <iostream>
#include <cmath>
#include "Angle.h"
using namespace std;
class Point
{
private:
	double x;
	double y;
public:
	Point(double X = 0, double Y = 0);
	double getx() { return x; }
	double gety() { return y; }
};

Point::Point(double X, double Y)
{
	x = X;
	y = Y;
}

class Line
{
private:
	Point start;
	Point end;
public:
	Line(Point a, Point b);
	double length();//±ß³¤
	Angle az();//·½Î»½Ç
};

Line::Line(Point a, Point b)
{
	start = a;
	end = b;
}

double Line::length()
{
	double dx = end.getx() - start.getx();
	double dy = end.gety() - start.gety();
	return sqrt(dx * dx + dy * dy);
}

Angle Line::az()
{
	double dx = end.getx() - start.getx();
	double dy = end.gety() - start.gety();
	double l = length();
	Angle a = acos(dx / l);
	if (dy < 0)
		a = 2 * PI - a;
	return a;
}