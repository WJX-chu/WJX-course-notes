#include "CFTRQ.h"
#include <iostream>
using namespace std;

//构造函数
CFTRQ::CFTRQ()
{
    length = 0;
    width = 0;
    height = 0;
    thick = 0;
}

CFTRQ::CFTRQ(double a, double b, double h, double t)
{
    length = a;
    width = b;
    height = h;
    thick = t;
}

//内表面积
double CFTRQ::NBMJ()
{
    double l_in = length - 2 * thick;
    double w_in = width - 2 * thick;
    double h_in = height - thick;
    CFT in(l_in, w_in, h_in);
    return in.BMJ() - l_in * w_in;
}

//外表面积
double CFTRQ::WBMJ()
{
    CFT out(length, width, height);
    return out.BMJ() - length * width;
}

//容积
double CFTRQ::RJ()
{
    double l_in = length - 2 * thick;
    double w_in = width - 2 * thick;
    double h_in = height - thick;
    CFT in(l_in, w_in, h_in);
    return in.TJ();
}

//容器所用材料体积
double CFTRQ::CLTJ()
{
    double l_in = length - 2 * thick;
    double w_in = width - 2 * thick;
    double h_in = height - thick;
    CFT in(l_in, w_in, h_in), out(length, width, height);
    return out.TJ() - in.TJ();
}

void CFTRQ::print()
{
    cout << "内表面积:" << NBMJ() << endl;
    cout << "外表面积:" << WBMJ() << endl;
    cout << "容积:" << RJ() << endl;
    cout << "容器所用材料体积:" << CLTJ() << endl;
    cout << endl;
}