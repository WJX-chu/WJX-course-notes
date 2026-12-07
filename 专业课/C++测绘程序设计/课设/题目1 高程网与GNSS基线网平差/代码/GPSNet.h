#pragma once                                             // 版本：VS2019（2022）
#include "LmtCdtAdj.h"                                   // 平差类
#include "LOOPS.h"
#include <string>                                        // C++字符串类
using namespace std;

/* GPS点类*/
class GPSPoint {
public:
	string name;                                        // 点名        
	double x;                                           // X坐标
	double y;                                           // Y坐标
	double z;                                           // Z坐标
	double x0;                                          // 近似坐标X0
	double y0;                                          // 近似坐标X0
	double z0;                                          // 近似坐标X0
	Mat Dxyz;                                           // GPS点的协方差阵
	bool fixed;                                         // 是否已知点标记
	int i;                                              // 点号 
	GPSPoint();
};

/* GPS基线向量类 */
class GPSBaseline {
public:
	GPSPoint* startPt;                               // 基线起点指针
	GPSPoint* endPt;                                 // 基线终点指针
	double deltx;                                    // 坐标增量X
	double delty;                                    // 坐标增量Y
	double deltz;                                    // 坐标增量Z
	double Dx[3][3];                                 // 基线向量协方差阵
	void calApmtCoordinates();                       // 未知点近似坐标计算
};

/* GPS网平差——蒋光伟等课程设计 */
class GPSNet {
public:
	GPSNet();                                            // 不带参数的构造函数 
	void setRobust(bool, double = LmtCdtAdj::getIteCdt());  // 抗差估计功能选择,设置迭代条件
	bool fInData(string infilename);                     // 文件输入GPS网数据函数 
	bool adj(string outfile);                            // GPS网闭合环计算及平差函数
	bool doAdj(string infilename, string outfilename);   // 平差计算
	virtual ~GPSNet();                                   // 析构函数(删除两个动态数组)
private:
	bool findLoops();                                    // 搜索最小独立闭合环
	bool calApmtCoordinates();                           // 计算未知点近似坐标
	bool setAdj();                                       // 设置平差模型据
	int findPointNo(string pointName);                   // 输入点名，返回对应的点号
	string netName;                                      // 网名
	int  obsNum;                                         // 观测值总数(基线数)
	int  allPointsNum;                                   // 总点数
	int  fixPointsNum;                                   // 已知控制点数
	int  N;                                              // 已输入名字的点个数 
	double m0;                                           // 先验单位权中误差
	GPSPoint* Pt;                                        // GPS点动态数组
	GPSBaseline* L;                                      // GPS基线动态数组
	LmtCdtAdj adjObject;                                 // 平差模型
	Loops loop;                                          // 闭合环子对象
};

/* GPSPoint类构造函数 */
GPSPoint::GPSPoint()
{
	x = y = z = x0 = y0 = z0 = UNK;                      // 数据初始化为未知数
	Dxyz.setRowsCols(3, 3);                              // 点位协方差矩阵
	fixed = false;                                       // 初始化为未知点(未知点多)
}

/* 未知点近似坐标计算 */
void GPSBaseline::calApmtCoordinates()
{
	if (startPt->x0 != UNK && endPt->x0 == UNK)          // 起点已知，终点未知
	{
		endPt->x0 = startPt->x0 + deltx;
		endPt->y0 = startPt->y0 + delty;
		endPt->z0 = startPt->z0 + deltz;
	}
	if (startPt->x0 == UNK && endPt->x0 != UNK)          // 终点已知，起点未知
	{
		startPt->x0 = endPt->x0 - deltx;
		startPt->y0 = endPt->y0 - delty;
		startPt->z0 = endPt->z0 - deltz;
	}
}

GPSNet::GPSNet()
{
	obsNum = allPointsNum = fixPointsNum = 0;
}

/* 析构函数(删除两个动态数组) */
GPSNet::~GPSNet()
{
	if (allPointsNum)
		delete[]Pt;
	if (obsNum)
		delete[]L;
	Pt = NULL;
	L = NULL;
}

/* 文件输入GPS网数据 */
bool GPSNet::fInData(string infilename)
{
	if (allPointsNum)
		delete[]Pt;
	if (obsNum)
		delete[]L;
	Pt = NULL;
	L = NULL;
	allPointsNum = obsNum = 0;                            // 重复计算时先释放动态数组
	ifstream in(infilename, ios::_Nocreate);              // 建立文件流,并打开输入文件
	if (!in)
	{
		cout << " GPS网平差错误: 数据文件：" << infilename << "不存在!" << endl;
		return false;
	}
	//1 输入网的基本信息
	string name;
	in >> netName;                                        // 输入网名
	in >> obsNum;                                         // 输入观测值（基线）个数
	L = new GPSBaseline[obsNum];                          // 定义GPS基线数组
	in >> allPointsNum;                                   // 输入总点数
	Pt = new GPSPoint[allPointsNum];                      // 定义GPS点数组
	in >> fixPointsNum;                                   // 输入已知控制点数
	in >> m0;                                             // 输入单位权中误差
	//2 输入控制点信息	
	for (int i = 0; i < fixPointsNum; i++)
	{
		in >> Pt[i].name;                                 // 输入点名                     
		in >> Pt[i].x;                                    // 输入x坐标
		in >> Pt[i].y;                                    // 输入y坐标 
		in >> Pt[i].z;                                    // 输入z坐标
		Pt[i].fixed = true;                               // 已知控制点标记
		Pt[i].x0 = Pt[i].x;                               // 已知点近似坐标赋值
		Pt[i].y0 = Pt[i].y;
		Pt[i].z0 = Pt[i].z;
		Pt[i].i = i;                                      // 已知控制点编号，从0到fixPointsNum-1
	}
	// 输入未知点相关信息（名字在后面输入）
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		Pt[i].fixed = false;                              // 未知点标记
		Pt[i].i = i;                                      // 为未知点编号,从fixPointsNum到allPointsNum-1
	}
	N = fixPointsNum;                                     // 已输入名字的点的个数
	// 输入观测值 
	for (int i = 0; i < obsNum; i++)
	{
		in >> name;                                       // 输入起点名
		int nn = findPointNo(name);                       // 得到点名对应的点号
		if (nn >= 0)                                      // 若返回点号正常
			L[i].startPt = &(Pt[nn]);
		else
		{
			cout << "GPSnet::File_In_GPS_Net()错误：输入点名个数大于总点数！" << endl;
			return false;
		}
		in >> name;                                       // 输入终点名  
		nn = findPointNo(name);                           // 得到点名对应的点号
		if (nn >= 0)
			L[i].endPt = &(Pt[nn]);
		else
		{
			cout << "GPSnet::File_In_GPS_Net()错误：输入点名个数大于总点数！" << endl;
			return false;
		}
		in >> L[i].deltx >> L[i].delty >> L[i].deltz;     // 输入基线向量
		for (int b = 0; b < 3; b++)                       // 输入协方差阵数据
			for (int c = 0; c < 3; c++)
				in >> L[i].Dx[b][c];
	}
	if (N != allPointsNum)                                //  文件正确性判断
	{
		cout << infilename << "错误: 文件提供总点数不正确/基线断点名错误!" << endl;
		return false;
	}
	in.close();										      // 关闭输入流及关联文件
	// 向屏幕输出原始平差文件
	cout << "************ GPS网平差文件： " << infilename << " 输入数据：************" << endl;
	cout << "     " << netName << "  " << obsNum << "  " << allPointsNum << "   "
		<< fixPointsNum << "   " << m0 << endl << endl;
	cout.precision(12);
	cout << "1.1 控制点数据" << endl;
	for (int i = 0; i < fixPointsNum; i++)                // 已知控制点数据
		cout << "     " << Pt[i].name << "   " << Pt[i].x << "   " << Pt[i].y << "   " << Pt[i].z << endl;
	cout << endl;
	cout << "1.2 基线向量数据" << endl << endl;
	for (int i = 0; i < obsNum; i++)                      // 基线向量数据
	{
		cout << "  基线向量" << i + 1 << ":" << endl;
		cout << "     " << L[i].startPt->name << "  " << L[i].endPt->name << "  "
			<< L[i].deltx << "     " << L[i].delty << "     " << L[i].deltz << endl;
		cout << "    协方差阵:" << endl;
		for (int b = 0; b < 3; b++)
		{
			cout << "                ";
			for (int c = 0; c < 3; c++)
				cout << L[i].Dx[b][c] << "  ";
			cout << endl;
		}
		cout << endl;
	}
	return true;
}

/* 未知点近似坐标计算 */
bool GPSNet::calApmtCoordinates()
{
	int n, time = 0;                                      // time为迭代计算次数
	cout << endl << endl << "     未知点近似坐标计算......    " << endl << endl;
	do {
		time++;
		n = 0;                                            // 近似坐标标志，=1表示仍有点近似坐标未知
		for (int i = 0; i < obsNum; i++)                  // 由基线向量计算近似坐标
			L[i].calApmtCoordinates();
		for (int i = 0; i < obsNum; i++)
			if (L[i].startPt->x0 == UNK || L[i].endPt->x0 == UNK)
			{
				n = 1;                                    // 仍有点近似坐标未知
				break;
			}
		if (time > 2 * obsNum)                            // 迭代过多说明不能计算
		{
			cout << "  GPS网平差GPSNet::Set_X0()错误：以下GPS未知点近似坐标不能计算：" << endl;
			for (int i = fixPointsNum; i < allPointsNum; i++)
				if (Pt[i].x0 == UNK || Pt[i].y0 == UNK)
					cout << "  " << Pt[i].name;           // 输出不能计算点名
			cout << endl;
			return false;
		}
	} while (n == 1);
	cout << "     未知点近似坐标：    " << endl << endl;
	cout.precision(10);
	for (int i = fixPointsNum; i < allPointsNum; i++)
		cout << "      " << Pt[i].name << "  " << Pt[i].x0 << "  " << Pt[i].y0 << "  " << Pt[i].z0 << endl;
	return true;
}

/* 设置平差模型adjObject的数据 */
bool GPSNet::setAdj()
{
	//1.平差模型矩阵阶数设置    
	adjObject.setMatsRowsCols(3 * obsNum, 3 * allPointsNum, 3 * fixPointsNum);
	// 设置平差模型矩阵阶数
	cout << endl << endl << "     平差模型数据计算，请稍等......    " << endl << endl;
	//2. 误差方程系数阵A计算
	for (int i = 0; i < obsNum; i++)
	{
		adjObject.A(3 * i, 3 * L[i].endPt->i) = 1;
		adjObject.A(3 * i + 1, 3 * L[i].endPt->i + 1) = 1;
		adjObject.A(3 * i + 2, 3 * L[i].endPt->i + 2) = 1;
		adjObject.A(3 * i, 3 * L[i].startPt->i) = -1;
		adjObject.A(3 * i + 1, 3 * L[i].startPt->i + 1) = -1;
		adjObject.A(3 * i + 2, 3 * L[i].startPt->i + 2) = -1;
	}
	cout << "     " << " 误差方程系数阵 A:  " << endl;
	cout << adjObject.A;
	cout << endl;
	//3.观测值权阵P计算
	Mat D(3 * obsNum, 3 * obsNum);
	for (int i = 0; i < obsNum; i++)
		for (int j = 3 * i; j < 3 * i + 3; j++)
			for (int k = 3 * i; k < 3 * i + 3; k++)
				D(j, k) = L[i].Dx[j - 3 * i][k - 3 * i] / m0 / m0;
	adjObject.P = D.inverse();
	if (adjObject.P.getRows() == 0)
		return false;
	cout << "      观测值权阵 P:  " << endl;
	cout << adjObject.P;
	cout << endl;
	//4. 误差方程常数项L计算
	for (int i = 0; i < obsNum; i++)
	{
		adjObject.l(3 * i, 0) = L[i].deltx - L[i].endPt->x0 + L[i].startPt->x0;
		adjObject.l(3 * i + 1, 0) = L[i].delty - L[i].endPt->y0 + L[i].startPt->y0;
		adjObject.l(3 * i + 2, 0) = L[i].deltz - L[i].endPt->z0 + L[i].startPt->z0;
	}
	cout << endl;
	cout << "     " << " 误差方程常数项 L：" << endl;
	cout << adjObject.l << endl;
	//5. 构造限制条件矩阵C和常数项W
	for (int i = 0; i < 3 * fixPointsNum; i++)
	{
		adjObject.C(i, i) = 1;
		adjObject.W(i, 0) = 0;
	}
	return true;
}

void GPSNet::setRobust(bool true_false, double m1_m0)
{
	adjObject.setRobust(true_false);
	if (true_false)
		adjObject.setIteCdt(m1_m0);
}

/* 输入点名，返回对应的点号 */
int GPSNet::findPointNo(string pointName)
{
	for (int k = 0; k < N; k++)
		if (pointName == Pt[k].name)                      // 与已保存的点名进行比较，若与某点名相同
			return k;							          // 返回该点号
	if (N > allPointsNum - 1)
		return -10000;                                    // 若所有点名已输入，未找到该名，返回错点号
	Pt[N].name = pointName;						          // 将该点名保存给还没有名字的未知点
	return N++;									          // 返回该点号，对已有点名个数N自加一次 
}

/* GPS网平差函数 */
bool GPSNet::adj(string outfile)
{
	//1. 近似坐标计算
	if (!calApmtCoordinates())
		return false;
	//2. 设置平差模型参数
	if (!setAdj())
		return false;
	//3.平差计算
	cout << endl << "     正在平差计算，请稍等......    " << endl << endl;
	if (!adjObject.doAdj())
		return false;				                      // 平差计算
	for (int i = fixPointsNum; i < allPointsNum; i++)	  // 未知点坐标及精度计算
	{
		Pt[i].x = Pt[i].x0 + adjObject.X(3 * i, 0);
		Pt[i].y = Pt[i].y0 + adjObject.X(3 * i + 1, 0);
		Pt[i].z = Pt[i].z0 + adjObject.X(3 * i + 2, 0);	  // 未知点坐标计算
		for (int l = 0; l < 3; l++)
			for (int m = 0; m < 3; m++)                   // 设置未知点协方差矩阵
				Pt[i].Dxyz(l, m) = adjObject.DXX(3 * i + l, 3 * i + m);
	}
	//4. 平差结果屏幕输出：
	cout << endl << "     " << " 验后单位权中误差：+-" << adjObject.m0 << endl << endl << " 未知数改正数dX:  " << endl;
	cout << adjObject.X;
	cout << endl << "     " << " 观测值改正数V:" << endl;
	cout << adjObject.V;
	cout << endl << "     " << " 未知点坐标及协方差阵 ：" << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		cout.precision(11);
		cout << "   " << Pt[i].name << "点XYZ坐标 :" << Pt[i].x << "  " << Pt[i].y << "  " << Pt[i].z << endl;
		double mP = sqrt(Pt[i].Dxyz.trace());
		cout.precision(5);
		cout << "    点位中误差    mP = +-" << mP << endl;
		cout << "    协方差阵：" << endl << Pt[i].Dxyz << endl;
	}
	//5.  平差结果文件保存:
	ofstream out(outfile);
	out.precision(11);
	cout.precision(11);
	if (!out) cout << "GPSnet Error：Can not open save file：" << outfile << "!" << endl;
	if (adjObject.getRobust())
		out << "         GPS网" << netName << "(抗差估计 |m1-m0|/m1<=：" << adjObject.getIteCdt() << ")平差计算" << endl;
	else
		out << "         GPS网" << netName << "最小二乘平差计算   " << endl;
	out << "1. 原始数据：   " << endl << endl;
	out << "    " << netName << "   " << obsNum << "   " << allPointsNum << "  " << fixPointsNum << "  " << m0 << endl;
	out << "1.1 已知控制点数据   " << endl;
	for (int i = 0; i < fixPointsNum; i++)
		out << "    " << Pt[i].name << "   " << Pt[i].x << "   " << Pt[i].y << "   " << Pt[i].z << endl;
	out << endl;
	out << "1.2 基线向量观测值   " << endl << endl;
	for (int i = 0; i < obsNum; i++)
	{
		out << "  基线向量" << i + 1 << ":" << endl;
		out << "    " << L[i].startPt->name << "   " << L[i].endPt->name << "   " << L[i].deltx
			<< "   " << L[i].delty << "   " << L[i].deltz << endl;
		out << "    协方差阵:" << endl;
		for (int b = 0; b < 3; b++)
		{
			out << "             ";
			for (int c = 0; c < 3; c++)
				out << L[i].Dx[b][c] << "  ";
			out << endl;
		}
		out << endl;
		out << endl;
	}

	out << "2. 闭合环闭合差计算与精度检验" << endl << endl;
	int pa = 0;                                  // 通过检验的环数
	for (int i = 0; i < loop.Ringnum; i++)       // 遍历闭合环
	{
		Ring& ring = loop.rings[i];
		int sideNum = ring.n;
		double fx = 0;                           // x方向闭合差
		double fy = 0;                           // y方向闭合差
		double fz = 0;                           // z方向闭合差
		double w_x = 0;
		double w_y = 0;
		double w_z = 0;
		out << "   环 " << i + 1 << "（边数：" << sideNum << "，总长度：" << ring.length << "）：" << endl;
		out << "       边号   起点    终点   方向    基线长     dx     dy     dz" << endl;
		for (int j = 0; j < sideNum; j++)        // 遍历环中基线
		{
			X_F_C_Range& side = ring.Line[j];
			int sideNo = side.Rnum;              // 基线序号
			double dx = L[sideNo].deltx;         // 坐标差
			double dy = L[sideNo].delty;
			double dz = L[sideNo].deltz;
			w_x += L[sideNo].Dx[0][0];           // 协方差阵对角元素
			w_y += L[sideNo].Dx[1][1];
			w_z += L[sideNo].Dx[2][2];
			if (side.direct)
			{
				fx += dx;
				fy += dy;
				fz += dz;
				out << "       " << sideNo + 1 << "       "
					<< side.startpt->name << "    " << side.endpt->name
					<< "    -->    " << side.length << "      "
					<< dx << "    " << dy << "    " << dz << "    " << endl;
			}
			else
			{
				fx -= dx;
				fy -= dy;
				fz -= dz;
				out << "       " << sideNo + 1 << "       "
					<< side.startpt->name << "    " << side.endpt->name
					<< "    <--    " << side.length << "      "
					<< -dx << "    " << -dy << "    " << -dz << "    " << endl;
			}
		}
		double fs = sqrt(fx * fx + fy * fy + fz * fz);
		double wx, wy, wz, ws;                    // 限差
		wx = 3 * sqrt(w_x);                       // x方向
		wy = 3 * sqrt(w_y);                       // y方向
		wz = 3 * sqrt(w_z);                       // z方向
		ws = sqrt(wx * wx + wy * wy + wz * wz);   // 全长
		out << "       x方向闭合差 " << fx << " m" << endl;
		out << "       x方向限差 ±" << wx << " m" << endl;
		out << "       y方向闭合差 " << fy << " m" << endl;
		out << "       y方向限差 ±" << wy << " m" << endl;
		out << "       z方向闭合差 " << fz << " m" << endl;
		out << "       z方向限差 ±" << wz << " m" << endl;
		out << "       全长闭合差 " << fs << " m" << endl;
		out << "       全长限差 ±" << ws << " m" << endl;
		if (fabs(fx) >= wx)
			out << "       结果：x方向超限！" << endl;
		if (fabs(fy) >= wy)
			out << "       结果：y方向超限！" << endl;
		if (fabs(fz) >= wz)
			out << "       结果：z方向超限！" << endl;
		if (fabs(fs) >= ws)
			out << "       结果：全长超限！" << endl;
		if (fabs(fx) < wx && fabs(fy) < wy && fabs(fz) < wz && fabs(fs) < ws)
		{
			out << "       结果：通过检验" << endl;
			pa++;
		}
		out << endl;
	}
	out << "   总环数：" << loop.Ringnum << endl;
	out << "   通过检验的环数：" << pa << endl;
	out << "   未通过检验的环数：" << loop.Ringnum - pa << endl << endl;

	out << "3. 平差数据：" << endl << endl;
	out << "   3.1  误差方程系数阵： " << endl;
	out << adjObject.A;
	out << endl << endl;
	out << "   3.2  误差方程权阵： " << endl;
	out << adjObject.P;
	out << endl << endl;
	out << "   3.3  未知点近似坐标： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		out << "     ";
		out << Pt[i].name << "   " << Pt[i].x0 << "  " << Pt[i].y0 << "  " << Pt[i].z0 << "  ";
		out << endl;
	}
	out << endl << endl;
	out << "   3.4  误差方程常数项： " << endl;
	out << adjObject.l << endl;
	out << endl;

	out << "4. 平差结果 " << endl << endl;
	out << "   4.1  观测值改正数V： " << endl;
	out << adjObject.V;
	out << endl << endl;
	out << "   4.2  平差单位权中误差m0：+-" << adjObject.m0 << endl;
	out << endl << endl;
	out << "   4.3  未知数改正数dx：" << endl;
	out << adjObject.X;
	out << endl << endl;
	out << "   4.4  未知点坐标及其协方差矩阵： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		out.precision(12); cout.precision(12);
		out << "   " << Pt[i].name << "点XYZ坐标 :" << Pt[i].x << "  " << Pt[i].y << "  " << Pt[i].z << endl;
		double mP = sqrt(Pt[i].Dxyz(0, 0) + Pt[i].Dxyz(1, 1) + Pt[i].Dxyz(2, 2));
		out.precision(5);
		out << "    点位中误差    mP = +-" << mP << endl;
		out << "    协方差阵：" << endl << Pt[i].Dxyz << endl;
	}
	out.close();
	return true;
}

/* 搜索最小独立闭合环 */
bool GPSNet::findLoops()
{
	loop.Set_Num(allPointsNum, obsNum);      // 初值设置，总点数-点数，观测值数-边数
	for (int i = 0; i < obsNum; i++)         // 循环输入每条边的起点、终点、长度
	{
		double len = sqrt(pow(L[i].deltx, 2) + pow(L[i].delty, 2) + pow(L[i].deltz, 2)); // 基线长度
		loop.In_Range(L[i].startPt->name, L[i].endPt->name, len);
	}
	loop.Find_rings();	                      // 搜索最小独立闭合环
	cout << "************ 高程网 " << netName << " 最小独立闭合环信息 ************" << endl;
	cout << "独立闭合环总数：" << loop.Ringnum << endl;
	loop.Print_Rings();                       // 输出独立环信息
	return true;
}

/* 平差计算 */
bool GPSNet::doAdj(string infilename, string outfilename)
{
	if (!fInData(infilename) || !findLoops())
	{
		cout << "****************** 闭合环搜索失败！ ****************" << endl;
		cout << endl << endl;
		return false;
	}
	else if (!adj(outfilename))
	{
		cout << "************** GPS基线网 " << netName << " 平差失败！*************" << endl;
		return false;
	}
	cout << "************** GPS基线网 " << netName << " 平差成功！*************" << endl;
	cout << "GPS基线网平差计算数据保存文件：" << outfilename << endl << endl;
	cout << endl << endl;
	return true;
}