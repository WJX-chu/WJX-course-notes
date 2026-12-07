#include "TXZG.h"
#include <iostream>
using namespace std;

//构造函数
TXZG::TXZG() : in(), out()
{
    h = 0.0;
}

TXZG::TXZG(Circle R_out, Circle R_in, double H) : in(R_in), out(R_out)
{
    h = H;
}

//内壁面积
double TXZG::NBMJ()
{
    return in.C() * h;
}

//外壁面积
double TXZG::WBMJ()
{
    return out.C() * h;
}

//材料体积
double TXZG::CLTJ()
{
    return (out.S() - in.S()) * h;
}

//内部空间体积
double TXZG::NBKJ()
{
    return in.S() * h;
}

void TXZG::print()
{
    cout << "内壁面积:" << NBMJ() << endl;
    cout << "外壁面积:" << WBMJ() << endl;
    cout << "材料体积:" << CLTJ() << endl;
    cout << "内部空间体积:" << NBKJ() << endl;
    cout << endl;
}