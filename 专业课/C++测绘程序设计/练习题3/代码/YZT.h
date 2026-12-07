#pragma once
#include "Circle.h"
#include "Object.h"

class YZT : public Circle, public Object
{
private:
    double h; //高
public:
    YZT(); //构造函数
    ~YZT() {}
    YZT(double r, double h);
    double BMJ(); //表面积
    double TJ(); //体积
    double getR() const { return Circle::getR(); }  //底面半径
    double getH() const { return h; }  // 获取高度
    void print(); //输出函数
};