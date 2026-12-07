#pragma once
#include "CFX.h"
#include "Object.h"

class CFT :public CFX, public Object
{
private:
	double h; //高
public:
    CFT(); //构造函数
    ~CFT() {}
    CFT(double length, double width, double height);
    double BMJ(); //表面积
    double TJ(); //体积
    void print(); //输出函数
};

