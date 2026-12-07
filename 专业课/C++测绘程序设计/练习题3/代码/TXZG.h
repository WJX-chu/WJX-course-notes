#pragma once
#include "Circle.h"

class TXZG : public Circle
{
private:
    Circle in; //内圆
    Circle out; //外圆
    double h; //高
public:
    TXZG();
    ~TXZG() {};
    TXZG(Circle R_out, Circle R_in, double H);
    double NBMJ(); //内壁面积
    double WBMJ(); //外壁面积
    double CLTJ(); //材料体积
    double NBKJ(); //内部空间体积
    void print(); //输出函数
};