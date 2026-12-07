#pragma once
#include "Angle.h"
#include <string>
#include <fstream>
#include <math.h>
using namespace std;

/* 曲线点类 */
class Point
{
public:
	string name;                                  // 点名
	double mile;                                  // 里程
	double X;                                     // X坐标
	double Y;                                     // Y坐标
	Point();
};

/* 曲线类 */
class Curve
{
public:
	double R;                                     // 圆曲线半径 (m)
	Angle alpha;                                  // 转角 (度.分分秒秒)
	double ls;                                    // 缓和曲线长 (m)
	double K_ZH;                                  // ZH点里程
	double X_ZH;                                  // ZH点X坐标
	double Y_ZH;                                  // ZH点Y坐标
	Angle AZ;                                     // 起始方位角 (度.分分秒秒)
	bool r_or_l;                                  // true右转, false左转
	Curve();
};

/* 圆曲线计算类 */
class CurveCalculate
{
public:
	CurveCalculate();
	~CurveCalculate();
	bool fInData(string filename);				  // 从文件读入数据
	bool fOutResult(string outfile);              // 输出结果到文件
	bool doCal(string infile, string outfile);    // 文件对文件处理
private:
	bool calElement();                            // 计算曲线要素
	bool calMainPoint();                          // 计算主点里程与坐标
	void coordTransform_r(double x_chord, double y_chord, double X_base, double Y_base,
		double theta, double& X, double& Y);	  // 弦线支距->大地坐标转换（右转）
	void coordTransform_l(double x_chord, double y_chord, double X_base, double Y_base,
		double theta, double& X, double& Y);      // 弦线支距->大地坐标转换（左转）
	Curve params;                                 // 曲线参数
	Point* mainPts;                               // 主点数组（5个）
	double T;                                     // 切线长
	double L;                                     // 曲线长
	double E;                                     // 外矢距
	double D;                                     // 切曲差
	double p;                                     // 内移量
	double q;                                     // 切垂距
	double b0;                                    // 缓和曲线角
	double K_ZH, X_ZH, Y_ZH;                      // ZH点
	double K_HY, X_HY, Y_HY;                      // HY点
	double K_QZ, X_QZ, Y_QZ;                      // QZ点
	double K_YH, X_YH, Y_YH;                      // YH点
	double K_HZ, X_HZ, Y_HZ;                      // HZ点
	int Type;                                     // 曲线类型：0=单圆曲线, 1=缓和曲线
};

/* Point类构造函数 */
Point::Point()
{
	name = "test";
	mile = X = Y = UNK;
}

/* Curve类构造函数 */
Curve::Curve()
{
	R = UNK;
	ls = 0;
	K_ZH = UNK;
	X_ZH = UNK;
	Y_ZH = UNK;
	r_or_l = true;
}

/* CurveCalculate类构造函数 */
CurveCalculate::CurveCalculate()
{
	mainPts = NULL;
	T = L = E = D = UNK;
	p = q = b0 = UNK;
	K_ZH = K_HY = K_QZ = K_YH = K_HZ = UNK;
	X_ZH = X_HY = X_QZ = X_YH = X_HZ = UNK;
	Y_ZH = Y_HY = Y_QZ = Y_YH = Y_HZ = UNK;
	Type = 0;
}

/* CurveCalculate类析构函数 */
CurveCalculate::~CurveCalculate()
{
	if (mainPts)
		delete[] mainPts;
	mainPts = NULL;
}

/* 从文件读入数据 */
bool CurveCalculate::fInData(string filename)
{
	ifstream in(filename, ios::_Nocreate);
	if (!in)
	{
		cout << "圆曲线计算错误：输入数据文件 " << filename << " 不存在！" << endl;
		return false;
	}

	in >> Type;                                      // 曲线类型：0=单圆曲线, 1=缓和曲线
	double alpha_deg, az_deg;
	in >> params.R;									 // 圆曲线半径
	in >> alpha_deg;								 // 转角
	params.alpha.setAngleDegree(alpha_deg);			 // 设置为弧度
	in >> params.ls;								 // 缓和曲线长
	in >> params.K_ZH;								 // ZH点里程
	in >> params.X_ZH;								 // ZH点坐标
	in >> params.Y_ZH;
	in >> az_deg;									 // 起始方位角
	params.AZ.setAngleDegree(az_deg);				 // 设置为弧度
	if (params.alpha.getRadian() > 0)
		params.r_or_l = true;
	else
		params.r_or_l = false;

	if (Type == 1 && params.ls <= 0)
	{
		cout << "缓和曲线计算错误：缓和曲线长ls必须大于0！" << endl;
		in.close();
		return false;
	}
	in.close();

	// 屏幕输出原始数据
	cout << "\n******************** 圆曲线计算原始数据 ********************" << endl;
	if (Type == 0)
		cout << "    曲线类型：单圆曲线" << endl;
	else
		cout << "    曲线类型：缓和曲线" << endl;
	cout << "    半径R = " << params.R << " m" << endl;
	cout << "    转角α = " << params.alpha << endl;
	cout << "    缓和曲线长ls = " << params.ls << " m" << endl;
	cout << "    ZH里程K_ZH = " << params.K_ZH << " m" << endl;
	cout << "    ZH坐标X_ZH = " << params.X_ZH << ", Y_ZH = " << params.Y_ZH << endl;
	cout << "    起始方位角AZ = " << params.AZ << endl;
	if (params.r_or_l)
		cout << "    转向：右转" << endl;
	else
		cout << "    转向：左转" << endl;
	return true;
}

/* 弦线支距->大地坐标转换（右转） */
void CurveCalculate::coordTransform_r(double x_chord, double y_chord, double X_base, double Y_base,
	double theta, double& X, double& Y)
{
	X = X_base + x_chord * cos(theta) - y_chord * sin(theta);
	Y = Y_base + x_chord * sin(theta) + y_chord * cos(theta);
}

/* 弦线支距->大地坐标转换（左转） */
void CurveCalculate::coordTransform_l(double x_chord, double y_chord, double X_base, double Y_base,
	double theta, double& X, double& Y)
{
	X = X_base + x_chord * cos(theta) + y_chord * sin(theta);
	Y = Y_base + x_chord * sin(theta) - y_chord * cos(theta);
}

/* 计算曲线要素 */
bool CurveCalculate::calElement()
{
	double alpha_rad = fabs(params.alpha.getRadian());
	double R = params.R;
	if (Type == 0)  // 单圆曲线
	{
		T = R * tan(alpha_rad / 2);									     // 切线长
		L = R * alpha_rad;												 // 曲线长
		E = R * (1 / cos(alpha_rad / 2) - 1);                            // 外矢距
		D = 2 * T - L;											         // 切曲差
		p = q = b0 = 0;
	}
	else  // 缓和曲线
	{
		double ls = params.ls;                                            // 缓和曲线长
		p = pow(ls, 2) / (24 * R) - pow(ls, 4) / (2688 * pow(R, 2));      // 内移量
		q = ls / 2 - pow(ls, 3) / (240 * pow(R, 2));                      // 切垂距
		b0 = ls / (2 * R);                                                // 缓和曲线角
		T = (R + p) * tan(alpha_rad / 2) + q;                             // 切线长
		double L0 = R * (alpha_rad - 2 * b0);                             // 圆曲线长度
		L = 2 * ls + L0;                                                  // 曲线长
		E = (R + p) * (1 / cos(alpha_rad / 2) - 1);                       // 外矢距
		D = 2 * T - L;                                                    // 切曲差
	}

	cout << "\n******************** 曲线要素计算结果 ********************" << endl;
	cout << "    切线长 T = " << T << " m" << endl;
	cout << "    曲线长 L = " << L << " m" << endl;
	cout << "    外矢距 E = " << E << " m" << endl;
	cout << "    切曲差 D = " << D << " m" << endl;
	if (Type == 1)
	{
		cout << "    内移量 p = " << p << " m" << endl;
		cout << "    切垂距 q = " << q << " m" << endl;
		Angle b0_angle;
		b0_angle.setRadian(b0);
		cout << "    缓和曲线角 β = " << b0_angle << endl;				   // 输出为度分秒格式
	}
	return true;
}

/* 计算主点里程与坐标 */
bool CurveCalculate::calMainPoint()
{
	double alpha_rad = fabs(params.alpha.getRadian()); // 转角
	double R = params.R;							   // 圆曲线半径
	double az_rad = params.AZ.getRadian();			   // 起始方位角
	bool r_or_l = params.r_or_l;                       // 转向

	// 1. 主点里程计算
	K_ZH = params.K_ZH;

	if (Type == 0)  // 单圆曲线
	{
		K_HY = K_ZH;                                   // 无HY点，与ZH重合
		K_QZ = K_ZH + L / 2;
		K_YH = K_ZH + L;                               // 无YH点，与HZ重合
		K_HZ = K_YH;
	}
	else  // 缓和曲线
	{
		K_HY = K_ZH + params.ls;
		K_QZ = K_ZH + L / 2;
		K_YH = K_ZH + L - params.ls;
		K_HZ = K_ZH + L;
	}

	// 2. 主点坐标计算
	// 2.1 ZH点（已知）
	X_ZH = params.X_ZH;
	Y_ZH = params.Y_ZH;

	// 2.2 HZ点：从ZH沿切线方向前进T
	double az_HZ;
	if (r_or_l)
		az_HZ = az_rad + alpha_rad;
	else
		az_HZ = az_rad - alpha_rad;
	X_HZ = X_ZH + T * cos(az_HZ);
	Y_HZ = Y_ZH + T * sin(az_HZ);

	// 2.3 QZ点（曲中点）
	double az_QZ, az_perp;
	if (r_or_l)
	{
		az_QZ = az_rad + alpha_rad / 2;
		az_perp = az_rad + PI / 2;
	}
	else
	{
		az_QZ = az_rad - alpha_rad / 2;
		az_perp = az_rad - PI / 2;
	}
	X_QZ = X_ZH + T * cos(az_QZ) + E * cos(az_perp);
	Y_QZ = Y_ZH + T * sin(az_QZ) + E * sin(az_perp);

	// 2.4 HY点和YH点
	if (Type == 1)
	{
		double ls = params.ls;
		// HY点：从ZH沿缓和曲线前进ls
		// 缓和曲线支距
		double x_h = ls - pow(ls, 2) / (40 * pow(R, 2)) + pow(ls, 2) / (3456 * pow(R, 4));
		double y_h = pow(ls, 2) / (6 * R) - ls / (336 * pow(R, 3)) + pow(ls, 3) / (42240 * pow(R, 4));

		// HY点弦线方位角
		double az_h;
		if (r_or_l)
			az_h = az_rad + b0 / 3;
		else
			az_h = az_rad - b0 / 3;
		if (r_or_l)
			coordTransform_r(x_h, y_h, X_ZH, Y_ZH, az_h, X_HY, Y_HY);
		else
			coordTransform_l(x_h, y_h, X_ZH, Y_ZH, az_h, X_HY, Y_HY);

		// YH点：从HZ沿反方向前进ls
		double az_h2;
		if (r_or_l)
			az_h2 = az_HZ + PI - b0 / 3;
		else
			az_h2 = az_HZ + PI + b0 / 3;

		if (r_or_l)
			coordTransform_r(x_h, y_h, X_HZ, Y_HZ, az_h2, X_YH, Y_YH);
		else
			coordTransform_l(x_h, y_h, X_HZ, Y_HZ, az_h2, X_YH, Y_YH);
	}
	else
	{
		// 单圆曲线：HY=ZH，YH=HZ
		X_HY = X_ZH;
		Y_HY = Y_ZH;
		X_YH = X_HZ;
		Y_YH = Y_HZ;
	}

	// 3. 创建主点数组
	if (mainPts)
		delete[] mainPts;
	mainPts = new Point[5];
	mainPts[0].name = "ZH";	mainPts[0].mile = K_ZH;
	mainPts[0].X = X_ZH; mainPts[0].Y = Y_ZH;

	mainPts[1].name = "HY";	mainPts[1].mile = K_HY;
	mainPts[1].X = X_HY; mainPts[1].Y = Y_HY;

	mainPts[2].name = "QZ";	mainPts[2].mile = K_QZ;
	mainPts[2].X = X_QZ; mainPts[2].Y = Y_QZ;

	mainPts[3].name = "YH";	mainPts[3].mile = K_YH;
	mainPts[3].X = X_YH; mainPts[3].Y = Y_YH;

	mainPts[4].name = "HZ";	mainPts[4].mile = K_HZ;
	mainPts[4].X = X_HZ; mainPts[4].Y = Y_HZ;
	return true;
}


/* 输出结果到文件 */
bool CurveCalculate::fOutResult(string outfile)
{
	ofstream ou(outfile);
	if (!ou)
	{
		cout << "圆曲线计算错误：不能打开保存文件 " << outfile << "！" << endl;
		return false;
	}

	ou.precision(12);
	ou << "************************ 圆曲线计算结果 ************************" << endl;
	if (Type == 0)
		ou << "    曲线类型：单圆曲线" << endl;
	else
		ou << "    曲线类型：缓和曲线" << endl;
	ou << "    半径R = " << params.R << " m" << endl;
	ou << "    转角α = " << params.alpha << endl;
	ou << "    缓和曲线长ls = " << params.ls << " m" << endl;
	if (params.r_or_l)
		ou << "    转向：右转" << endl;
	else
		ou << "    转向：左转" << endl;
	ou << endl;

	ou << "******************** 曲线要素 ********************" << endl;
	ou << "    切线长 T = " << T << " m" << endl;
	ou << "    曲线长 L = " << L << " m" << endl;
	ou << "    外矢距 E = " << E << " m" << endl;
	ou << "    切曲差 D = " << D << " m" << endl;
	if (Type == 1)
	{
		ou << "    内移量 p = " << p << " m" << endl;
		ou << "    切垂距 q = " << q << " m" << endl;
		Angle b0_angle;
		b0_angle.setRadian(b0);
		ou << "    缓和曲线角 β = " << b0_angle << endl;
	}
	ou << endl;
	ou << "******************** 主点信息 ********************" << endl;
	ou << "    主点     里程(K)        X坐标          Y坐标" << endl;
	for (int i = 0; i < 5; i++)
	{
		if (Type == 0 && (i == 1 || i == 3))      // 单圆曲线不输出HY和YH
			continue;
		ou << "    " << mainPts[i].name << "    " << mainPts[i].mile
			<< "    " << mainPts[i].X << "    " << mainPts[i].Y << endl;
	}
	ou.close();

	cout << "\n******************** 主点里程与坐标 ********************" << endl;
	cout << "    主点  里程(K)    X坐标      Y坐标" << endl;
	for (int i = 0; i < 5; i++)
	{
		if (Type == 0 && (i == 1 || i == 3))
			continue;
		cout << "    " << mainPts[i].name << "    " << mainPts[i].mile
			<< "    " << mainPts[i].X << "    " << mainPts[i].Y << endl;
	}
	cout << "\n曲线计算完成，结果已保存至：" << outfile << endl << endl;
	return true;
}

/* 文件对文件处理 */
bool CurveCalculate::doCal(string infile, string outfile)
{
	if (!fInData(infile))
		return false;
	if (!calElement() || !calMainPoint())
	{
		cout << "****************** 曲线计算失败！ ******************" << endl;
		return false;
	}
	if (!fOutResult(outfile))
		return false;
	cout << "****************** 曲线计算成功！ ****************" << endl;
	cout << endl << endl;
	return true;
}