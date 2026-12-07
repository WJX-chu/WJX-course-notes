#include "YL.h"
#include <iostream>
using namespace std;

// 构造函数
YL::YL() :YZT(), handle() {}

YL::YL(double R_end, double H_end, double R_handle, double H_handle)
	:YZT(R_end, H_end), handle(R_handle, H_handle) {}

//表面积
double YL::BMJ()
{
	double R = handle.getR();//手柄半径
	double H = handle.getH();//手柄长
	double S = 2 * PI * R * H;
	double r = YZT::getR();//两端半径
	double h = YZT::getH();//两端高
	double s = YZT::BMJ() - PI * R * R;
	return 2 * s + S;
}

//体积
double YL::TJ()
{
	return 2 * YZT::TJ() + handle.TJ();
}

//输出函数
void YL::print()
{
	cout << "两端半径为" << YZT::getR() << " 高为" << YZT::getH()
		<< ",手柄半径为 " << handle.getR() << " 高为" << handle.getH() 
		<< "的哑铃" << endl;
	cout << "表面积:" << BMJ() << endl;
	cout << "体积:" << TJ() << endl;
	cout << endl;
}