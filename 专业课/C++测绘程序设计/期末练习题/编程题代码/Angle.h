#pragma once                                 // 版本：VS2019（2022）
#if !defined PI                              // 若无PI定义
#define PI 3.14159265358979312               // 定义圆周率
#endif
#include "Mat.h"                             // 矩阵类头文件
using namespace std;

/* Angle类定义
   Angle类用于处理角度的计算与数据转换问题*/
class Angle{                            
  public:
	Angle(double x=0);                       // 构造函数（也可将弧度数x转化为Angle对象）
	void setRadian(double x);                // 以弧度制值对Angle对象赋值
	void setAngleDegree(double x);           // 以角度制值对Angle对象赋值
	double getAngleDegree();                 // 返回角度制值
	double getRadian();                      // 返回弧度制值
	operator double();                       // Angle向double的类型转换（用于角度的四则运算）
	void operator -=(Angle &A);              // 重载运算符-=，进行角度的弧度减运算
	Angle operator =(const Angle &A);        // 重载运算符=，进行角度的赋值运算
	Angle operator =(double A);              // 重载运算符=，进行角度的赋值运算
	void operator +=(Angle &A);              // 重载运算符+=，进行角度的弧度加运算
	friend istream &operator >>(istream & in,Angle &A); // 流输入Angle的角度制值
	friend ostream &operator <<(ostream & ou,Angle  A); // 流输出Angle的角度制值 
	int secDigitNum;                         // 秒值的输出位数(小数点前后位数之和)                                   
  private:    
	double calRadian(double x);              // 计算角度制数x的弧度制值
	double radian;                           // 弧度制的角度值
};
/***********************************************************************************/
/***********************************************************************************/

/* 带一个缺省值的构造函数（还可将double类型数转化为一个Angle） */
Angle::Angle(double x)
{
	secDigitNum = 3;         // 角度制值秒的<<输出位数，缺省输出3位秒值（含一位小数）
	radian = x;              // 弧度值赋值  
}

/* 输出角度制值，不改变角度的值 */
ostream& operator <<(ostream& ou, Angle A)
{
	bool flag = true;                        // 正负标志：正数为true，负数为false
	double RE = A.getAngleDegree();          
	if (fabs(RE)<1E-15) 
		RE = 0;                              // 若角度制值<10的负15次方，输出0
	if (RE<0) 
	{ 
        flag = false; 
		RE = -RE; 
	}                                        // 负数按正数取整计算     
	RE += 1E-9;                              // RE为度.分秒(加1E-5秒处理取整计算错误)
	int DU = int(RE);                        // 计算度
	RE = (RE - DU) * 100;
	int FEN = int(RE);                       // 计算分
	RE = (RE - FEN) * 100;                   // 计算秒
	RE -= 1E-5;                              // (减去1E-5秒)
	ou.width(4);                             // 度输出4位
	if (!flag) 
	{                                        // 若角度为负
		DU = -DU;
		if (DU == 0)ou << "  -0°";           // 分或秒为负
		else ou << DU << "°";                // 输出负角度
	}
	else
		ou << DU << "°";                     // 输出正角度
	if (FEN < 10) ou << 0;
	ou << FEN << "′";	                     // 输出分值
	if (RE < 10)
		ou << 0;
	ou << setFloat(RE, A.secDigitNum - 2) << "″";  
	                                         // 输出秒值(保留Second_N-2位小数)
	return ou;
}

istream& operator >>(istream& in, Angle& A)
{
	double SS;
	in >> SS;                                // 输入角度的度.分秒值
	A.setAngleDegree(SS);                    // 用角度函数对成员变量HD赋值
	return in;
}

void Angle::operator -=(Angle& A)
{
	this->radian -= A.radian;                // 用弧度制数进行角度的减运算
}

Angle Angle::operator=(const Angle& A)
{
	this->radian = A.radian;                 // 进行角度的赋值运算
	return *this;							 // 返回当前对象
}

Angle Angle::operator=(double A)
{
	this->radian = A;						 // 进行弧度制的赋值运算
	return *this;
}

void Angle::operator +=(Angle& A)
{
	this->radian += A.radian;                // 进行角度的加运算
}


/* 计算角度值x的弧度制值 */
double Angle::calRadian(double x)
{
	double angle = x;
	bool zf;                                 // 正或负值  
	if (angle >= 0) 
		zf = true;                           // 若角度值为正
	else                                     // 若角度为负
	{
		zf = false;
		angle = -angle;
	}
	double a, b;
	angle += 1E-7;                           // 对小数位数过少的处理（加0.001秒）
	angle = modf(angle, &a);                 // 分离度值：a为度，angle为小数的分秒值
	angle = modf(angle * 100.0, &b);         // 分离分值：b为分，angle为小数的秒值
	angle *= 100;                            // 秒值
	double ru = 180.0 / PI * 60 * 60;
	radian = (a + b / 60.0 + angle / 3600) * PI / 180.0 - 0.001 / ru; 
	if (!zf) 
		radian = -radian;                    // 改为负值
	return radian;
}

/* 返回角度的弧度制值radian */
double Angle::getRadian()
{
	return radian;
}

/* 返回角度的角度制值（°.′″） */
double Angle::getAngleDegree()
{
	double angle = radian;
	double JD;
	bool zf;                                 // 以下过程将HD的值化为角度
	if (angle >= 0) 
		zf = true;                           // 判断角度正、负
	else
	{
		zf = false;
		angle = -angle;
	}
	double ru = 180 / PI * 60 * 60;
	angle += 1E-5 / ru;						 // 对小数位数过少的处理(加1E-5秒对应弧度)
	double a, b, c;
	angle = modf(angle * 180.0 / PI, &a);    // 分离度值
	angle = modf(angle * 60.0, &b);			 // 分离分值
	angle = modf(angle * 60.0, &c);			 // 分离秒值
	JD = a + b * 0.01 + (c + angle) * 0.0001 - 1E-9;
	if (!zf) 
		JD = -JD;
	return JD;								 // 返回角度制值
}

/* 通过角度制数值对角度对象赋值 */
void Angle::setAngleDegree(double x)
{
	calRadian(x); 
}

/* 通过弧度制数值对角度对象赋值 */
void Angle::setRadian(double x)
{
	radian = x;
}

/* Angle向double类型的转换函数 */
Angle::operator double()
{
	return radian;		                     // 返回角度对象的弧度制值（用于角度的运算）           
}
/***********************************************************************************/
