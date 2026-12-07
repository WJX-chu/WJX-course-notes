#pragma once
#include<string>
using namespace std;

class Point
{
public:
	//声明构造函数
	Point(string nam, double x, double y);  // 构造函数
	Point(Point& A);                        // 拷贝构造函数
	Point();                                // 缺省构造函数
	~Point() {};                            // 析构函数
	string getName() const { return name; }
	double getX() const { return X; }
	double getY() const { return Y; }
	void setX(double x) { X = x; }
	void setY(double y) { Y = y; }
	void SetName(string name);              // 设置点名
	void SetData(double x, double y);       // 设置坐标
	void ShowPoint();                       // 显示点信息
	double dist();                          // 计算到原点的距离
	friend int main();                      // 在main函数中需要访问Point类对象的坐标X、Y
	friend class Line;                      // 在Line类中需要访问Point对象的私有成员
	friend class Lines;                     // 在Lines类中需要访问Point对象的私有成员
private:
	string name;         // 点名
	double X;            // X坐标
	double Y;            // Y坐标
};

Point::Point(string nam, double x, double y)
{
	SetName(nam);
	SetData(x, y);
}
Point::Point(Point& A)
{
	name = A.name;
	X = A.X;
	Y = A.Y;
}
Point::Point()
{
	name = "";
	X = Y = 0;
}
void Point::SetData(double x, double y)
{
	X = x;
	Y = y;
}
void Point::ShowPoint()
{
	cout.width(6);
	cout << name << " X=" << X << "   Y=" << Y << endl;
}
void Point::SetName(string nam)
{
	name = nam;
}
double Point::dist()
{
	double dis = sqrt(X * X + Y * Y);
	return dis;
}