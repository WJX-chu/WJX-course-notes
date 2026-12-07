#pragma once
const double PI = 3.1415926535;

class Circle 
{
private:
    double r; //半径
public:
    Circle(); //构造函数
    Circle(double R);
    double C(); //周长
    double S(); //面积
    double getR() const { return r; }  // 获取半径
    void print(); //输出函数
};