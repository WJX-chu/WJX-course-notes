#pragma once
#include "YZT.h"

class YZTRQ : public YZT
{
private:
	double radius;
	double height;
	double thick;
public:
	YZTRQ(); //构造函数
	~YZTRQ() {};
	YZTRQ(double r, double h, double d);
	double CLTJ(); //材料体积
	double NBTJ(); //内部体积
	void print(); //输出函数
};