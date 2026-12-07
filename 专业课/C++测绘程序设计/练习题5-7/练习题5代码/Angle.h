#pragma once                                 // 版本：VS2019（2022）
#if !defined PI                              // 若无PI定义
#define PI 3.14159265358979312               // 定义圆周率
#endif
#include "Mat.h"                             // 矩阵类头文件
using namespace std;

/* Angle类定义
   Angle类用于处理角度的计算与数据转换问题*/
class Angle {
public:
	Angle(double x = 0);                     // 构造函数（也可将弧度数x转化为Angle对象）
	void setRadian(double x);                // 以弧度制值对Angle对象赋值
	void setAngleDegree(double x);           // 以角度制值对Angle对象赋值
	double getAngleDegree();                 // 返回角度制值
	double getRadian();                      // 返回弧度制值
	operator double();                       // Angle向double的类型转换（用于角度的四则运算）
	void operator -=(Angle& A);              // 重载运算符-=，进行角度的弧度减运算
	Angle operator =(const Angle& A);        // 重载运算符=，进行角度的赋值运算
	Angle operator =(double A);              // 重载运算符=，进行角度的赋值运算
	void operator +=(Angle& A);              // 重载运算符+=，进行角度的弧度加运算
	friend istream& operator >>(istream& in, Angle& A); // 流输入Angle的角度制值
	friend ostream& operator <<(ostream& ou, Angle  A); // 流输出Angle的角度制值 
	int secDigitNum;                         // 秒值的输出位数(小数点前后位数之和)                                   
private:
	double calRadian(double x);              // 计算角度制数x的弧度制值
	double radian;                           // 弧度制的角度值
};