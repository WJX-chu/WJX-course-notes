#pragma once                                                  // 版本：VS2019（2022）
#include "LmtCdtAdj.h"                                        // 包含平差类
#include "Angle.h"                                            // 包含角度类
#include <string>                                             // 包含C++字符串类
using namespace std;

class Coordinate3D                                            // 空间三维坐标
{
public:
	Coordinate3D();
	string name;                                              // 点名 
	double X0;                                                // 原坐标系x坐标
	double Y0;                                                // 原坐标系y坐标
	double Z0;                                                // 原坐标系z坐标             
	double X1;                                                // 新坐标系x坐标
	double Y1;                                                // 新坐标系y坐标
	double Z1;                                                // 新坐标系z坐标
	bool fix;                                                 // 是否重合点的标记，=true时为重合点
	double mP;                                                // 转换点位误差
	Mat DPP;                                                  // 转换后点位协方差阵
};

/* 严密空间三维坐标系转换类 */
class Coordinate3DTransfor  
{
public:
	bool fInData(string filename);                            // 文件输入转换数据
	bool cal();                                               // 转换参数计算与坐标转换
	bool fileOut(string resultfile);                          // 文件保存计算结果
	bool transfor3DCoordinate(string infile,string outfile);  // 文件对文件数据处理
	     // 由infile文件输入数据，计算并保存到文件outfile。出错，返回false
	void setRobust(bool t_f,double m1_m0=LmtCdtAdj::getIteCdt());  
	     // 选择使用抗差估计方法计算转换参数,并给出m0变化率条件		
	Coordinate3DTransfor();
	~Coordinate3DTransfor();
private:
	bool calParameter();				                      //  转换参数计算
	void transfor(Coordinate3D &P);			                  //  单点坐标转换
	int fixPointsNum;				                          //  重合点个数
	int traPointsNum;				                          //  转换点个数
	Coordinate3D *fixPts;                                     //  重合点动态数组
	Coordinate3D *transforPts;                                //  转换点动态数组
	LmtCdtAdj adjObject;                                      //  转换参数平差模型
	Mat X;						                              //  转换模型（七参数）
	Mat DXX;					                              //  转换模型协方差矩阵
	double m0;					                              //  平差单位权中误差
};

/***********************************************************************************/

/* 三维坐标类Coordinate3D构造函数 */
Coordinate3D::Coordinate3D()
{
	name = "";
	X0 = X1 = Y0 = Y1 = Z0 = Z1 = mP = UNK;                   // 点数据初始化为未知
	fix = false;                                              // 点位性质初始化为转换点
	DPP.setRowsCols(3, 3);                                    // 点位精度协方差矩阵维数设定
}

/* 严密三维坐标转换类Coordinate3DTransfor构造函数 */
Coordinate3DTransfor::Coordinate3DTransfor()
{
	fixPointsNum = traPointsNum = 0;
	DXX.setRowsCols(7, 7);                                    // 转换参数协方差矩阵阶数设定
	X.setRowsCols(7, 1);                                      // 转换参数阶数设定
}

/* 是否使用抗差估计方法计算转换参数 */
void Coordinate3DTransfor::setRobust(bool true_or_false, double m1_m0)
{
	adjObject.setRobust(true_or_false);   // 函数参数=true进行抗差估计，=false不进行抗差估计
	if (true_or_false)
		adjObject.setIteCdt(m1_m0);
}

Coordinate3DTransfor::~Coordinate3DTransfor()
{
	if (fixPointsNum) 
		delete[]fixPts;                                       // 释放重合点占用的内存空间   
	if (traPointsNum)  
		delete[]transforPts;                                  // 释放转换点占用的内存空间
	fixPts = NULL;
	transforPts = NULL;
	fixPointsNum = traPointsNum = 0;
}

/* 坐标转换计算 */
bool Coordinate3DTransfor::cal()
{
	// 1 转换参数计算
	if (!calParameter())
	{
		cout << "严密空间直角坐标系转换计算错误: 转换参数计算失败！" << endl;;
		return false;
	}
	// 2 坐标转换
	for (int i = 0; i < traPointsNum; i++)
		transfor(transforPts[i]);                             // 逐点进行坐标转换
	return true;
}

/* 文件输入转换文件数据 */
bool Coordinate3DTransfor::fInData(string  filename)
{
	if (fixPointsNum) 
		delete[]fixPts;                                       // 释放重合点占用的内存空间   
	if (traPointsNum)  
		delete[]transforPts;                                  // 释放转换点占用的内存空间
	fixPts = transforPts = NULL;
	fixPointsNum = traPointsNum = 0;                          // 重复计算时释放动态数组
	ifstream in(filename, ios::_Nocreate);
	if (!in)
	{
		cout << "严密空间三维坐标系转换错误:输入数据文件 " << filename << " 不存在 ！" << endl;
		return false;					                      // 数据输入失败
	}
	in >> fixPointsNum;                                       // 输入重合点个数
	in >> traPointsNum;                                       // 输入转换点个数
	fixPts = new Coordinate3D[fixPointsNum];                  // 创建重合点动态数组
	transforPts = new Coordinate3D[traPointsNum];             // 创建转换点动态数组
	adjObject.setMatsRowsCols(3 * fixPointsNum, 7);           // 设置平差对象相关矩阵阶数 
	for (int i = 0; i < fixPointsNum; i++)                    // 输入重合点数据
		in >> fixPts[i].name >> fixPts[i].X0 >> fixPts[i].Y0 >> fixPts[i].Z0 >> fixPts[i].X1 >> fixPts[i].Y1 >> fixPts[i].Z1;
	for (int i = 0; i < traPointsNum; i++)                    // 输入转换点数据
		in >> transforPts[i].name >> transforPts[i].X0 >> transforPts[i].Y0 >> transforPts[i].Z0;
	in.close();						                          // 关闭打开文件
	cout << "***********空间三维坐标系坐标转换文件：" << filename << " 原始数据***********" << endl;
	cout << endl << "    1.重合点数:" << fixPointsNum << endl;
	cout << "    2.转换点数:" << traPointsNum << endl;
	cout << endl << "    3.重合点数据：" << endl;
	cout.precision(12);
	cout << "     点名         X(old)          Y(old)          Z(old)         "
		<< " X(new)          Y(new)          Z(new) " << endl;
	for (int i = 0; i < fixPointsNum; i++)
	{
		cout.width(8); cout << fixPts[i].name;
		cout.width(16); cout << fixPts[i].X0;
		cout.width(16); cout << fixPts[i].Y0;
		cout.width(16); cout << fixPts[i].Z0;
		cout.width(16); cout << fixPts[i].X1;
		cout.width(16); cout << fixPts[i].Y1;
		cout.width(16); cout << fixPts[i].Z1 << endl;
	}
	cout << "    4.转换点数据：" << endl;
	cout << "     点名         X(old)          Y(old)          Z(old) " << endl;
	for (int i = 0; i < traPointsNum; i++)
	{
		cout.width(8); cout << transforPts[i].name;
		cout.width(16); cout << transforPts[i].X0;
		cout.width(16); cout << transforPts[i].Y0;
		cout.width(16); cout << transforPts[i].Z0 << endl;
	}
	return true;                                             // 数据输入成功
}

/* 文件保存计算结果 */
bool Coordinate3DTransfor::fileOut(string  resultfile)
{
	// 1 文件保存
	ofstream ou(resultfile);
	if (!ou)
	{
		cout << " 严密空间三维坐标转换错误：不能打开保存文件：" << resultfile << "!" << endl;
		return false;
	}
	ou << "**********************************坐标转换原始数据************************************" << endl;
	ou << endl << "    1.重合点数:" << fixPointsNum << endl;
	ou << "    2.转换点数:" << traPointsNum << endl;
	ou << endl << "    3.重合点数据：" << endl;
	ou.precision(11);
	ou << "     点名         X(old)          Y(old)          Z(old)         "
		<< " X(new)          Y(new)          Z(new) " << endl;
	for (int i = 0; i < fixPointsNum; i++)
	{
		ou.width(8);  ou << fixPts[i].name;
		ou.width(16); ou << fixPts[i].X0;
		ou.width(16); ou << fixPts[i].Y0;
		ou.width(16); ou << fixPts[i].Z0;
		ou.width(16); ou << fixPts[i].X1;
		ou.width(16); ou << fixPts[i].Y1;
		ou.width(16); ou << fixPts[i].Z1 << endl;
	}
	ou << "    4.转换点数据：" << endl;
	ou << "     点名         X(old)          Y(old)          Z(old) " << endl;
	for (int i = 0; i < traPointsNum; i++)
	{
		ou.width(8); ou << transforPts[i].name;
		ou.width(16); ou << transforPts[i].X0;
		ou.width(16); ou << transforPts[i].Y0;
		ou.width(16); ou << transforPts[i].Z0 << endl;
	}
	if (adjObject.getRobust())                               // 判断是否采用了抗差估计方法
		ou << "**********************转换参数(抗差估计：|m1-m0|/m1<=" << adjObject.getIteCdt() << ")************************" << endl;
	else
		ou << "***************************************转换参数**************************************" << endl;
	ou << endl << "     X轴坐标平移量dX：" << X(0, 0) << endl;
	ou << "     Y轴坐标平移量dY：" << X(1, 0) << endl;
	ou << "     Z轴坐标平移量dZ：" << X(2, 0) << endl;
	ou << "     尺度缩放系数K= " << X(6, 0) << endl;
	Angle An; An.secDigitNum = 8;
	An = X(5, 0);
	ou << "     坐标系旋转参数Wx：" << An << endl;
	An = X(4, 0);
	ou << "     坐标系旋转参数Wy：" << An << endl;
	An = X(3, 0);
	ou << "     坐标系旋转参数Wz：" << An << endl;
	ou << endl << "     转换参数计算单位权中误差 m0: +-" << m0 << endl;
	ou << endl << "     转换参数协方差阵DXX: " << endl;
	ou.precision(5);
	ou << DXX << endl << endl;
	ou << "*************************************坐标转换结果*************************************" << endl;
	ou << endl << "     点名         X(old)          Y(old)          Z(old) "
		<< "         X(new)          Y(new)          Z(new) " << endl;
	for (int i = 0; i < traPointsNum; i++)
	{
		ou.precision(12);
		ou.width(8); ou << transforPts[i].name;
		ou.width(16); ou << transforPts[i].X0;
		ou.width(16); ou << transforPts[i].Y0;
		ou.width(16); ou << transforPts[i].Z0;
		ou.width(16); ou << transforPts[i].X1;
		ou.width(16); ou << transforPts[i].Y1;
		ou.width(16); ou << transforPts[i].Z1 << endl;
		ou.precision(5);
		ou << "      转换点位误差： +-" << transforPts[i].mP << endl;
		ou << "      转换坐标协方差阵：" << endl;
		ou << transforPts[i].DPP << endl;
	}
	ou << "*************************************坐标转换结束*************************************" << endl;
	ou.close();
	// 2 屏幕输出  
	if (adjObject.getRobust())                               // 判断是否采用了抗差估计方法
		cout << "**********************转换参数(抗差估计：|m1-m0|/m1<=" << adjObject.getIteCdt() << ")************************" << endl;
	else
		cout << "***************************************转换参数**************************************" << endl;
	cout << endl << "     X轴坐标平移量dX：" << X(0, 0) << endl;
	cout << "     Y轴坐标平移量dY：" << X(1, 0) << endl;
	cout << "     Z轴坐标平移量dZ：" << X(2, 0) << endl;
	cout << "     尺度缩放系数K= " << X(6, 0) << endl;
	An = X(5, 0);
	cout << "     坐标系旋转参数Wx：" << An << endl;
	An = X(4, 0);
	cout << "     坐标系旋转参数Wy：" << An << endl;
	An = X(3, 0);
	cout << "     坐标系旋转参数Wz：" << An << endl;
	cout << endl << "     转换参数计算单位权中误差 m0: +-" << m0 << endl;
	cout << endl << "     转换参数协方差阵DXX: " << endl;
	cout.precision(5);
	cout << DXX << endl;
	cout << "*************************************坐标转换结果*************************************" << endl;
	cout << endl << "     点名         X(old)          Y(old)          Z(old) "
		<< "         X(new)          Y(new)          Z(new) " << endl;
	for (int i = 0; i < traPointsNum; i++)
	{
		cout.precision(12);
		cout.width(8); cout << transforPts[i].name;
		cout.width(16); cout << transforPts[i].X0;
		cout.width(16); cout << transforPts[i].Y0;
		cout.width(16); cout << transforPts[i].Z0;
		cout.width(16); cout << transforPts[i].X1;
		cout.width(16); cout << transforPts[i].Y1;
		cout.width(16); cout << transforPts[i].Z1 << endl;
		cout.precision(5);
		cout << "      转换点位误差： +-" << transforPts[i].mP << endl;
		cout << "      坐标协方差阵：" << endl;
		cout << transforPts[i].DPP;
	}
	cout << "***************************严密空间三维坐标系坐标转换成功!****************************" << endl;
	cout << "YM_空间三维坐标系坐标转换计算数据保存文件：" << resultfile << endl << endl << endl;
	return true;
}

/* 转换参数平差计算 */
bool Coordinate3DTransfor::calParameter()                   // 张政2014260403
{
	adjObject.P.setUnitMat();                               // 误差方程权阵设置为单位阵
	double threshold[2];									// 迭代中，参数改正数最大值
	Mat R0(3 * fixPointsNum, 3 * fixPointsNum), N(3 * fixPointsNum, 1), M(3 * fixPointsNum, 3);
	Mat Xt(3 * fixPointsNum, 1), XYZ0(3 * fixPointsNum, 1), dXYZ(3 * fixPointsNum, 1);
	X.set0();
	X(6, 0) = 1;											// 缩放系数初始值设为1
	for (int i = 0; i < fixPointsNum; i++)
	{
		Xt(3 * i, 0) = fixPts[i].X1;						// 新坐标系下坐标          
		Xt(3 * i + 1, 0) = fixPts[i].Y1;
		Xt(3 * i + 2, 0) = fixPts[i].Z1;
		XYZ0(3 * i, 0) = fixPts[i].X0;						// 原坐标系下坐标
		XYZ0(3 * i + 1, 0) = fixPts[i].Y0;
		XYZ0(3 * i + 2, 0) = fixPts[i].Z0;
	}
	do 
	{
		for (int i = 0; i < fixPointsNum; i++)
		{
			R0(3 * i, 3 * i) = cos(X(3, 0)) * cos(X(4, 0));	// 计算近似旋转矩阵R0
			R0(3 * i, 3 * i + 1) = cos(X(3, 0)) * sin(X(4, 0)) * sin(X(5, 0)) + sin(X(3, 0)) * cos(X(5, 0));
			R0(3 * i, 3 * i + 2) = sin(X(3, 0)) * sin(X(5, 0)) - cos(X(3, 0)) * sin(X(4, 0)) * cos(X(5, 0));
			R0(3 * i + 1, 3 * i) = -sin(X(3, 0)) * cos(X(4, 0));
			R0(3 * i + 1, 3 * i + 1) = cos(X(3, 0)) * cos(X(5, 0)) - sin(X(3, 0)) * sin(X(4, 0)) * sin(X(5, 0));
			R0(3 * i + 1, 3 * i + 2) = sin(X(3, 0)) * sin(X(4, 0)) * cos(X(5, 0)) + cos(X(3, 0)) * sin(X(5, 0));
			R0(3 * i + 2, 3 * i) = sin(X(4, 0));
			R0(3 * i + 2, 3 * i + 1) = -cos(X(4, 0)) * sin(X(5, 0));
			R0(3 * i + 2, 3 * i + 2) = cos(X(4, 0)) * cos(X(5, 0));
			dXYZ(3 * i, 0) = X(0, 0);						// 坐标原点平移参数
			dXYZ(3 * i + 1, 0) = X(1, 0);
			dXYZ(3 * i + 2, 0) = X(2, 0);
		}
		N = R0 * XYZ0;										// 计算矩阵N
		Mat l = -1.0 * dXYZ - X(6, 0) * N;					// 中间矩阵
		for (int i = 0; i < fixPointsNum; i++)
		{												    // 计算M矩阵
			M(3 * i, 0) = cos(X(3, 0)) * (fixPts[i].Y0 * cos(X(5, 0)) + fixPts[i].Z0 * sin(X(5, 0))) - fixPts[i].X0 * sin(X(3, 0)) * cos(X(4, 0))
				+ sin(X(3, 0)) * sin(X(4, 0)) * (fixPts[i].Z0 * cos(X(5, 0)) - fixPts[i].Y0 * sin(X(5, 0)));
			M(3 * i + 1, 0) = -sin(X(3, 0)) * (fixPts[i].Z0 * sin(X(5, 0)) + fixPts[i].Y0 * cos(X(5, 0))) - fixPts[i].X0 * cos(X(3, 0)) * cos(X(4, 0))
				+ cos(X(3, 0)) * sin(X(4, 0)) * (fixPts[i].Z0 * cos(X(5, 0)) - fixPts[i].Y0 * sin(X(5, 0)));
			M(3 * i + 2, 0) = 0;
			M(3 * i, 1) = cos(X(3, 0)) * cos(X(4, 0)) * (fixPts[i].Y0 * sin(X(5, 0)) - fixPts[i].Z0 * cos(X(5, 0)))
				- fixPts[i].X0 * cos(X(3, 0)) * sin(X(4, 0));
			M(3 * i + 1, 1) = sin(X(3, 0)) * cos(X(4, 0)) * (fixPts[i].Z0 * cos(X(5, 0)) - fixPts[i].Y0 * sin(X(5, 0)))
				+ fixPts[i].X0 * sin(X(3, 0)) * sin(X(4, 0));
			M(3 * i + 2, 1) = sin(X(4, 0)) * (fixPts[i].Y0 * sin(X(5, 0)) - fixPts[i].Z0 * cos(X(5, 0))) + fixPts[i].X0 * cos(X(4, 0));
			M(3 * i, 2) = cos(X(3, 0)) * sin(X(4, 0)) * (fixPts[i].Y0 * cos(X(5, 0)) + fixPts[i].Z0 * sin(X(5, 0)))
				+ sin(X(3, 0)) * (fixPts[i].Z0 * cos(X(5, 0)) - fixPts[i].Y0 * sin(X(5, 0)));
			M(3 * i + 1, 2) = -sin(X(3, 0)) * sin(X(4, 0)) * (fixPts[i].Y0 * cos(X(5, 0)) + fixPts[i].Z0 * cos(X(5, 0)))
				+ cos(X(3, 0)) * (fixPts[i].Z0 * cos(X(5, 0)) - fixPts[i].Y0 * sin(X(5, 0)));
			M(3 * i + 2, 2) = -cos(X(4, 0)) * (fixPts[i].Y0 * cos(X(5, 0)) + fixPts[i].Z0 * sin(X(5, 0)));
		}
		for (int i = 0; i < fixPointsNum; i++)
		{												     // 计算误差方程系数阵            
			adjObject.A(3 * i, 0) = adjObject.A(3 * i + 1, 1) = adjObject.A(3 * i + 2, 2) = 1;
			adjObject.A(3 * i, 3) = X(6, 0) * M(3 * i, 0);
			adjObject.A(3 * i, 4) = X(6, 0) * M(3 * i, 1);
			adjObject.A(3 * i, 5) = X(6, 0) * M(3 * i, 2);
			adjObject.A(3 * i + 1, 3) = X(6, 0) * M(3 * i + 1, 0);
			adjObject.A(3 * i + 1, 4) = X(6, 0) * M(3 * i + 1, 1);
			adjObject.A(3 * i + 1, 5) = X(6, 0) * M(3 * i + 1, 2);
			adjObject.A(3 * i + 2, 3) = X(6, 0) * M(3 * i + 2, 0);
			adjObject.A(3 * i + 2, 4) = X(6, 0) * M(3 * i + 2, 1);
			adjObject.A(3 * i + 2, 5) = X(6, 0) * M(3 * i + 2, 2);
			adjObject.A(3 * i, 6) = N(3 * i, 0);
			adjObject.A(3 * i + 1, 6) = N(3 * i + 1, 0);
			adjObject.A(3 * i + 2, 6) = N(3 * i + 2, 0);
		}
		adjObject.l = l + Xt;								 // 误差方程常数项计算
		if (adjObject.doAdj())								 // 平差计算（若成功）
		{
			m0 = adjObject.m0;							     // 平差单位权中误差
			DXX = adjObject.DXX;							 // 转换参数协方差阵
		}
		else
		{
			cout << " 转换参数平差计算失败！" << endl;
			return false;
		}
		threshold[0] = threshold[1] = 0;
		for (int i = 0; i < 7; i++)
		{
			if (i<3 && fabs(adjObject.X(i, 0))>threshold[0])	  // 找平移参数最大改正数
				threshold[0] = fabs(adjObject.X(i, 0));
			if (i >= 3 && fabs(adjObject.X(i, 0)) > threshold[1]) // 找旋转与缩放最大改正数
				threshold[1] = fabs(adjObject.X(i, 0));
		}
		X = X + adjObject.X;                                // 用改正数计算模型参数
	} while (threshold[0] > 1e-5 || threshold[1] > 1e-9);	// 两种情况决定迭代条件	                                                 
	return true;
}

/* 单点坐标转换 */
void Coordinate3DTransfor::transfor(Coordinate3D& P)        // 张政2014260403
{
	Mat XYZ1(3, 1), XYZ0(3, 1), dXYZ(3, 1), R(3, 3);
	dXYZ(0, 0) = X(0, 0);									// 平移参数 
	dXYZ(1, 0) = X(1, 0);
	dXYZ(2, 0) = X(2, 0);
	XYZ0(0, 0) = P.X0;									    // 转换前坐标
	XYZ0(1, 0) = P.Y0;
	XYZ0(2, 0) = P.Z0;
	R(0, 0) = cos(X(3, 0)) * cos(X(4, 0));					// 计算转换矩阵R
	R(0, 1) = cos(X(3, 0)) * sin(X(4, 0)) * sin(X(5, 0)) + sin(X(3, 0)) * cos(X(5, 0));
	R(0, 2) = sin(X(3, 0)) * sin(X(5, 0)) - cos(X(3, 0)) * sin(X(4, 0)) * cos(X(5, 0));
	R(1, 0) = -sin(X(3, 0)) * cos(X(4, 0));
	R(1, 1) = cos(X(3, 0)) * cos(X(5, 0)) - sin(X(3, 0)) * sin(X(4, 0)) * sin(X(5, 0));
	R(1, 2) = sin(X(3, 0)) * sin(X(4, 0)) * cos(X(5, 0)) + cos(X(3, 0)) * sin(X(5, 0));
	R(2, 0) = sin(X(4, 0));
	R(2, 1) = -cos(X(4, 0)) * sin(X(5, 0));
	R(2, 2) = cos(X(4, 0)) * cos(X(5, 0));
	XYZ1 = dXYZ + X(6, 0) * R * XYZ0;						// 坐标转换
	P.X1 = XYZ1(0, 0);
	P.Y1 = XYZ1(1, 0);
	P.Z1 = XYZ1(2, 0);
	Mat A(3, 7), M(3, 3), N(3, 1);	         				// 计算转换点协方差阵
	M(0, 0) = cos(X(3, 0)) * (P.Y0 * cos(X(5, 0)) + P.Z0 * sin(X(5, 0))) - P.X0 * sin(X(3, 0)) * cos(X(4, 0))
		+ sin(X(3, 0)) * sin(X(4, 0)) * (P.Z0 * cos(X(5, 0)) - P.Y0 * sin(X(5, 0)));
	M(1, 0) = -sin(X(3, 0)) * (P.Z0 * sin(X(5, 0)) + P.Y0 * cos(X(5, 0))) - P.X0 * cos(X(3, 0)) * cos(X(4, 0))
		+ cos(X(3, 0)) * sin(X(4, 0)) * (P.Z0 * cos(X(5, 0)) - P.Y0 * sin(X(5, 0)));
	M(2, 0) = 0;
	M(0, 1) = cos(X(3, 0)) * cos(X(4, 0)) * (P.Y0 * sin(X(5, 0)) - P.Z0 * cos(X(5, 0))) - P.X0 * cos(X(3, 0)) * sin(X(4, 0));
	M(1, 1) = sin(X(3, 0)) * cos(X(4, 0)) * (P.Z0 * cos(X(5, 0)) - P.Y0 * sin(X(5, 0))) + P.X0 * sin(X(3, 0)) * sin(X(4, 0));
	M(2, 1) = sin(X(4, 0)) * (P.Y0 * sin(X(5, 0)) - P.Z0 * cos(X(5, 0))) + P.X0 * cos(X(4, 0));
	M(0, 2) = cos(X(3, 0)) * sin(X(4, 0)) * (P.Y0 * cos(X(5, 0)) + P.Z0 * sin(X(5, 0)))
		+ sin(X(3, 0)) * (P.Z0 * cos(X(5, 0)) - P.Y0 * sin(X(5, 0)));
	M(1, 2) = -sin(X(3, 0)) * sin(X(4, 0)) * (P.Y0 * cos(X(5, 0)) + P.Z0 * cos(X(5, 0)))
		+ cos(X(3, 0)) * (P.Z0 * cos(X(5, 0)) - P.Y0 * sin(X(5, 0)));
	M(2, 2) = -cos(X(4, 0)) * (P.Y0 * cos(X(5, 0)) + P.Z0 * sin(X(5, 0)));
	A(0, 0) = A(1, 1) = A(2, 2) = 1;						// 构成误差方程系数阵A           
	A(0, 3) = X(6, 0) * M(0, 0);
	A(0, 4) = X(6, 0) * M(0, 1);
	A(0, 5) = X(6, 0) * M(0, 2);
	A(1, 3) = X(6, 0) * M(1, 0);
	A(1, 4) = X(6, 0) * M(1, 1);
	A(1, 5) = X(6, 0) * M(1, 2);
	A(2, 3) = X(6, 0) * M(2, 0);
	A(2, 4) = X(6, 0) * M(2, 1);
	A(2, 5) = X(6, 0) * M(2, 2);
	N = R * XYZ0;
	A(0, 6) = N(0, 0);									    // 构成A阵          
	A(1, 6) = N(1, 0);
	A(2, 6) = N(2, 0);
	P.DPP = A * DXX * A.transpose();						// 计算转换点协方差矩阵
	P.mP = sqrt(P.DPP.trace());
}

/* 文件对文件数据处理
   由infile文件输入数据，计算并保存接过到文件outfile。若出错，返回false
*/
bool Coordinate3DTransfor::transfor3DCoordinate(string infile, string outfile)
{
	if (!fInData(infile))                                   // 数据输入
		return false;
	if (!cal())                                             // 数据处理
		return false;
	if (fileOut(outfile))                                   // 数据输出
		return false;
	return true;                                            // 计算成功
}
/***********************************************************************************/
