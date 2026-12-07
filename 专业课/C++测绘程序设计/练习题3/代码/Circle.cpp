#include "Circle.h"
#include <iostream>
using namespace std;

//构造函数
Circle::Circle() 
{
    r = 0.0;
}

Circle::Circle(double R)
{
    r = R;
}

//圆的周长
double Circle::C() 
{
    return 2 * PI * r;
}

//圆的面积
double Circle::S() 
{
    return PI * r * r;
}

void Circle::print()
{
    cout << "周长: " << C() << endl;
    cout << "面积: " << S() << endl;
    cout << endl;
}