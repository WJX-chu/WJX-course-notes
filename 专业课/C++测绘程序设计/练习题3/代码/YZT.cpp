#include "YZT.h"
#include <iostream>
using namespace std;

//构造函数
YZT::YZT() :Circle()
{
    h = 0.0;
}

YZT::YZT(double radius, double height) :Circle(radius)
{
    h = height;
}

//表面积
double YZT::BMJ()
{
    return 2 * S() + C() * h;
}

//体积
double YZT::TJ()
{
    return S() * h;
}

void YZT::print()
{
    cout << "表面积:" << BMJ() << endl;
    cout << "体积:" << TJ() << endl;
    cout << endl;
}