#include "CFX.h"
#include <iostream>
using namespace std;

// 不带参数的构造函数
CFX::CFX()
{
    a = 0.0;
    b = 0.0;
}

// 带两个参数的构造函数
CFX::CFX(double length,double width)
{
    a = length;
    b = width;
}

// 周长
double CFX::C()
{
    return 2 * (a + b);
}

// 面积
double CFX::S()
{
    return a * b;
}

void CFX::print()
{
    cout << "面积:" << S() << endl;
    cout << "周长:" << C() << endl;
    cout << endl;
}