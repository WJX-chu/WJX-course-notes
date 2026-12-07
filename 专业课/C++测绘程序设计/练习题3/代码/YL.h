#pragma once
#include "YZT.h"
class YL : public YZT
{
private:
	YZT handle; //手柄 
public:
	YL(); //构造函数
	~YL() {};
	// 两端的半径、高，手柄的半径、高
	YL(double R_end, double H_end, double R_handle, double H_handle);
	double BMJ(); //表面积
	double TJ(); //体积
	void print(); //输出函数
};