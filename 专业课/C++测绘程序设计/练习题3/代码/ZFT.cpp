#include "ZFT.h"
#include <iostream>
using namespace std;

//构造函数
ZFT::ZFT(double a) : CFT(a, a, a) {}

void ZFT::print()
{
    cout << "表面积: " << BMJ() << endl;
    cout << "体积: " << TJ() << endl;
    cout << endl;
}