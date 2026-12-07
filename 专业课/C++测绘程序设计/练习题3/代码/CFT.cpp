#include "CFT.h"
#include <iostream>
using namespace std;

// 构造函数
CFT::CFT() :CFX()
{
    h = 0.0;
}

CFT::CFT(double length, double width, double height):CFX(length, width)
{
    h = height;
}

// 表面积
double CFT::BMJ()
{
    return 2 * S() + C() * h;
}

// 体积
double CFT::TJ()
{
    return S() * h;
}

void CFT::print()
{
    cout << "表面积: " << BMJ() << endl;
    cout << "体积: " << TJ() << endl;
    cout << endl;
}