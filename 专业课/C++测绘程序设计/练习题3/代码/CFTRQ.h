#pragma once
#include "CFT.h"

class CFTRQ : public CFT
{
private:
    double length;
    double width;
    double height;
    double thick;
public:
    CFTRQ();//构造函数
    ~CFTRQ() {};
    CFTRQ(double a, double b, double h, double t);
    double NBMJ(); //内表面积
    double WBMJ(); //外表面积
    double RJ(); //容积
    double CLTJ(); //容器所用材料体积
    void print(); //输出函数
};