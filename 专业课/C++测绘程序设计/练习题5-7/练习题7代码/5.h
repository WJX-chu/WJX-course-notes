#pragma once                                           // 版本：VS2019（2022）
#include "LmtCdtAdj.h"
#include <string>
using namespace std;

/* 高程点类 */
class HeightPoint {
public:
	string name;                                     // 高程点名
	double H;                                        // 高程
	double H0;                                       // 近似高程
	double mH;                                       // 高程中误差
	bool fixed;                                      // 已知控制点=true;否则 =false;
	int i;                                           // 点号
	HeightPoint();
};

/* 测段类 */
class Line {
public:
	HeightPoint* startp;                             // 起点指针
	HeightPoint* endp;                               // 终点指针
	double length;                                   // 测段长度
	double h;                                        // 测段高差
	int style;                                       // 水准测量=1;三角高程=2
	bool calH0();                                    // 计算未知点近似高程 
};

/* 高程网平差类 */
class HeightNet {
public:
	HeightNet();										   // 构造缺省高程网 
	~HeightNet();										   // 析构函数
	void setRobust(bool, double = LmtCdtAdj::getIteCdt()); // 抗差估计开关
	bool fInData(string fname);							   // 文件输入高程网数据
	bool adj(string outfile);							   // 平差并进行数据保存
	bool doAdj(string infilename, string outfilename);	   // 文件对文件平差计算
	bool doAdjZero(string infilename, string outfilename); // 新增：近似高程为零的平差
private:
	bool setH0();										// 计算未知点的近似高程
	bool setH0_Zero();                                  // 新增：设置未知点近似高程为0
	void setAdj();										// 设置平差对象adjObject的数据
	int findPointNo(string pointName);					// 输入点名，返回对应的点号
	int surveyMode;								    	// 高程网类型(水准/三角高程)
	string netName;									    // 高程网名
	int allPointsNum;									// 总点数
	int fixPointsNum;									// 已知控制点数
	int obsNum;											// 观测值数
	int N;												// 已输入点名的点数
	double m0;											// 验前单位权中误差
	HeightPoint* Pt;									// 高程点子对象数组
	Line* L;											// 测段子对象数组
	LmtCdtAdj adjObject;                                // 平差子对象
};

/***********************************************************************************/
/* HeightPoint类构造函数 */
HeightPoint::HeightPoint()
{
	fixed = false;                                      // 点初始化为未知点（未知点多）
	H = H0 = mH = UNK;                                  // 数据初始化为未知
}

/* 未知点近似高程计算 */
bool Line::calH0()
{
	if (startp->H0 == UNK && endp->H0 == UNK || startp->H0 != UNK && endp->H0 != UNK)
		return false;									// 端点均已(未)知时，不进行计算
	else if (startp->H0 == UNK && endp->H0 != UNK)		// 起点未知、终点已知的计算
		startp->H0 = endp->H0 - h;
	else
		endp->H0 = startp->H0 + h;						// 起点已知、终点未知的计算
	return true;
}

HeightNet::HeightNet()
{
	obsNum = allPointsNum = fixPointsNum = 0;			// 基本信息未知
}

HeightNet::~HeightNet()
{
	if (allPointsNum != 0)
		delete[] Pt;                                    // 释放高程点数组
	if (obsNum != 0)
		delete[] L;                                     // 释放测段数组
	Pt = NULL;
	L = NULL;
}

/* 文件输入高程网数据 */
bool HeightNet::fInData(string fname)
{
	if (allPointsNum != 0)
		delete[] Pt;				                    // 释放高程点数组
	if (obsNum != 0)
		delete[] L;						                // 释放测段数组
	Pt = NULL;
	L = NULL;
	allPointsNum = obsNum = 0;							// 排除重复计算时多余释放动态数组
	ifstream in(fname, ios::_Nocreate);					// 建立文件流,并打开输入文件
	if (!in)
	{
		cout << "高程网平差错误：输入数据文件：" << fname << " 不存在/不能打开! " << endl;
		return false;
	}
	string name;										// 输入的点名    
	//1 输入高程网总体信息
	in >> netName;										// 输入高程网名         
	in >> obsNum;										// 输入测段个数
	in >> allPointsNum;									// 输入总点数
	in >> fixPointsNum;									// 输入已知点数
	in >> m0;											// 输入先验单位权中误差
	in >> surveyMode;									// 输入测量模式（1水准、2三角高程）
	Pt = new HeightPoint[allPointsNum];                 // 定义高程点数组
	L = new Line[obsNum];								// 定义测段数组
	//2 输入已知控制点信息	
	for (int i = 0; i < fixPointsNum; i++)
	{
		in >> Pt[i].name >> Pt[i].H;					// 从文件读入已知高程点的点名和高程
		Pt[i].fixed = true;								// 对已知高程点进行标记
		Pt[i].H0 = Pt[i].H;								// 控制点近似高程与已知高程相等
		Pt[i].mH = 0;									// 控制点高程中误差为0
		Pt[i].i = i;									// 对已知控制点进行编号，从0到fixPointsNum-1
	}
	for (int i = fixPointsNum; i < allPointsNum; i++)   // 输入未知点信息（点名在后面输入）    
	{
		Pt[i].fixed = false;							// 对未知点进行标记
		Pt[i].i = i;									// 对未知点编号,从fixPointsNum到allPointsNum-1
	}
	//3 输入观测值 
	N = fixPointsNum;									// 已输入名字的点的个数
	for (int i = 0; i < obsNum; i++)
	{
		in >> name;										// 输入起点名
		int nn = findPointNo(name);						// 得到起点名对应的点号
		if (nn >= 0)									// 若返回的点号有效
			L[i].startp = &(Pt[nn]);					// 起点指针指向对应点
		else
		{
			cout << "Hnet::Hnet_file_in()错误：输入点名个数大于总点数！" << endl;
			return false;
		}
		in >> name;										// 输入终点名  
		nn = findPointNo(name);							// 得到终点名对应的点号
		if (nn >= 0)									// 若点号有效
			L[i].endp = &(Pt[nn]);						// 终点指针指向该点
		else
		{
			cout << "Hnet::Hnet_file_in()错误：输入点名个数大于总点数！" << endl;
			return false;
		}
		in >> L[i].h;									// 输入测段高差
		in >> L[i].length;								// 输入测段长度
		L[i].style = surveyMode;						// 确定测量方式（与网方式相同）
	}
	in.close();											// 关闭数据文件
	//4 输入点数与给定点数核对
	if (N != allPointsNum)
	{
		cout << "高程网平差错误: 文件" << fname << "提供点数错误 !  " << endl;
		return false;
	}
	//5 屏幕输出文件数据
	cout.precision(8);
	cout << "************ 高程网平差文件： " << fname << " 输入数据：***********" << endl;
	cout << "     " << netName << "  " << obsNum << "  " << allPointsNum << "   "
		<< fixPointsNum << "   " << m0 << "  " << surveyMode << endl << endl;
	for (int i = 0; i < fixPointsNum; i++)				// 已知控制点数据
		cout << "     " << Pt[i].name << "   " << Pt[i].H << endl;
	cout << endl;
	for (int i = 0; i < obsNum; i++)					// 水准测段数据
		cout << "     " << L[i].startp->name << "  " << L[i].endp->name << "  " << L[i].h
		<< "  " << L[i].length << endl;
	return true;
}

/* 计算高程网未知点近似高程 */
bool HeightNet::setH0()
{
	cout << "\n     高程网：" << netName << " 未知点近似高程计算......\n\n";
	int n = 0, time = 0;								// 近似高程已知标记，迭代计算次数 
	do {
		time++;											// 统计迭代计算次数 
		n = 0;											// 近似高程标志，=1仍有近似高程未知
		for (int i = fixPointsNum; i < allPointsNum; i++)   // 检查近似高程计算需要
			if (Pt[i].H0 == UNK)						// 若某个未知点近似高程未知
			{
				n = 1;
				break;
			}
		if (n == 0)										// 全部未知点近似高程已算出
		{
			cout << "     未知点近似高程计算结果:\n\n";
			for (int k = fixPointsNum; k < allPointsNum; k++)// 输出近似高程不能计算的高程点名
				cout << "      " << Pt[k].name << "  " << Pt[k].H0 << endl;
			return true;
		}
		for (int i = 0; i < obsNum; i++)				// 由水准测段计算近似高程
			L[i].calH0();
		if (time > obsNum)								// 若循环计算次数超过观测值个数
		{
			cout << "高程网平差错误：以下未知点近似高程不能计算!" << endl;
			for (int k = fixPointsNum; k < allPointsNum; k++)
				if (Pt[k].H0 == UNK)
					cout << "  " << Pt[k].name;			// 输出近似高程不能计算的高程点名
			cout << endl;
			return false;								// 计算失败
		}
	} while (n == 1);
	return true;										// 计算成功      
}

/* 设置未知点近似高程为0 */
bool HeightNet::setH0_Zero()
{
	cout << "\n     高程网：" << netName << " 未知点近似高程设为0......\n\n";
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		Pt[i].H0 = 0.0;                                 // 所有未知点近似高程设为0
	}
	cout << "     未知点近似高程已全部设为0:\n\n";
	for (int k = fixPointsNum; k < allPointsNum; k++)
		cout << "      " << Pt[k].name << "  H0 = " << Pt[k].H0 << endl;
	return true;
}

/* 设置平差对象adjObject参数 */
void HeightNet::setAdj()
{
	cout << "\n\n     平差模型数据计算......    " << endl << endl;
	//1 平差数据准备（由高程网数据构造平差模型矩阵）  
	adjObject.m = obsNum;								// 观测值个数
	adjObject.n = allPointsNum;                         // 未知点个数（包含已知高程点数）
	adjObject.s = fixPointsNum;                         // 限制条件数（已知高程点数）
	adjObject.setMatsRowsCols(adjObject.m, adjObject.n, adjObject.s);
	// 设置平差模型相关矩阵的阶数
//2 观测值权阵P计算 
	for (int i = 0; i < adjObject.m; i++)
	{
		if (L[i].style == 1)							// 水准网定权
			adjObject.P(i, i) = 1 / L[i].length;        // 权与测段长度成反比
		if (L[i].style == 2)							// 三角高程网定权
			adjObject.P(i, i) = 1 / (L[i].length * L[i].length);
		// 权与测段长度平方成反比
	}
	cout << "      观测值权阵 :" << endl;
	cout << adjObject.P << endl;
	//3 误差方程系数阵A计算
	for (int i = 0; i < adjObject.m; i++)               // 每个观测值列一个误差方程
	{
		adjObject.A(i, L[i].endp->i) = 1;               // 终点号对应A的列元素设置为-1
		adjObject.A(i, L[i].startp->i) = -1;            // 起点号对应A的列元素设置为1
	}
	cout << "      误差方程系数阵:  " << endl;
	cout << adjObject.A << endl;
	//4 误差方程常数项计算
	for (int i = 0; i < adjObject.m; i++)               // V=AX-L 
	{                                                   // L=h-AX0
		adjObject.l(i, 0) = L[i].h - (L[i].endp->H0 - L[i].startp->H0);
		// 计算误差方程常数项
	}
	cout << "\n      误差方程常数项 ：" << endl;
	cout << adjObject.l << endl;
	//5 限制条件与常数项矩阵定义
	for (int i = 0; i < fixPointsNum; i++)				// 让已知点对应的高程改正数为0
	{
		adjObject.C(i, i) = 1;
		adjObject.W(i, 0) = 0;
	}
}

/* 抗差估计开关 */
void HeightNet::setRobust(bool t_or_f, double m1_m0)
{
	adjObject.setRobust(t_or_f);
	if (t_or_f) adjObject.setIteCdt(m1_m0);
}

/* 输入点名，返回对应的点号 */
int HeightNet::findPointNo(string P_name)
{
	for (int k = 0; k < N; k++)
		if (P_name == Pt[k].name)					     // 与已保存的点名进行比较，若与某点名相同
			return k;								     // 返回该点号
	if (N > allPointsNum - 1) return -10000;		     // 若所有点名已输入，未找到该名，返回错点号 
	Pt[N].name = P_name;							     // 将该点名保存给还没有名字的未知点
	return N++;										     // 返回该点号，对已有点名个数N自加一次 
}

/* 高程网平差函数 */
bool HeightNet::adj(string outfile)
{
	//1 高程网未知点近似坐标计算
	if (!setH0())										// 计算近似高程
		return false;
	//2 高程网平差对象aa数据计算与设置
	setAdj();											// 设定平差模型
	//3 高程网平差计算
	cout << "\n     正在进行高程网：" << netName << " 的平差计算，请稍等......\n\n";
	if (!adjObject.doAdj())								// 平差计算
	{
		cout << "高程网平差计算失败！" << endl;
		return false;
	}
	for (int i = fixPointsNum; i < allPointsNum; i++)	// 未知点高程及精度计算
	{
		Pt[i].H = Pt[i].H0 + adjObject.X(i, 0);         // 计算未知点高程
		Pt[i].mH = sqrt(adjObject.DXX(i, i));           // 计算未知点高程中误差
	}
	//4 结果屏幕输出：
	cout << "\n      平差单位权中误差：+-" << adjObject.m0 << endl;
	cout << "\n      未知数改正数dX:  " << endl;
	cout << adjObject.X << endl;
	cout << "\n      未知数协方差阵DXX:  " << endl;
	cout << adjObject.DXX << endl;
	cout << "\n      观测值改正数V:" << endl;
	cout << adjObject.V << endl;
	cout << "\n      未知点高程及精度 ：" << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		cout << "     " << Pt[i].name << "高程=" << Pt[i].H << "  +-" << Pt[i].mH << endl;
	cout << endl;
	//5 平差结果文件保存
	ofstream out(outfile);								// 打开文件
	if (!out)
	{
		cout << "高程网平差错误：不能打开保存文件：" << outfile << "!" << endl;
		return false;
	}
	out.precision(8);
	if (adjObject.getRobust())
		out << "         高程网" << netName << "(抗差估计 |m1-m0|/m1<= " << adjObject.getIteCdt() << ")平差计算   " << endl;
	else
		out << "         高程网" << netName << "(经典平差)平差计算   " << endl;
	out << "1. 原始数据：   " << endl << endl;
	out << "   1.1  高程网基本信息：" << endl;
	out << "     网名：" << netName << "   测段数：" << obsNum << "   总点数："
		<< allPointsNum << "  控制点数：" << fixPointsNum << "  单位权中误差：" << m0;
	if (surveyMode == 1)
		out << "  高程网类型：水准网" << endl;
	else out << "  高程网类型：三角高程网" << endl;
	out << endl << "   1.2  已知高程点：" << endl;
	for (int i = 0; i < fixPointsNum; i++)
		out << "    " << Pt[i].name << "   " << Pt[i].H << endl;
	out << endl;
	out << "   1.3  测段数据：" << endl;
	for (int i = 0; i < obsNum; i++)
		out << "    " << L[i].startp->name << "   " << L[i].endp->name << "   "
		<< L[i].h << "   " << L[i].length << endl;
	out << endl;
	out << "2. 平差数据：" << endl << endl;
	out << "   2.1  未知点近似高程： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		out << "     " << Pt[i].name << "   " << Pt[i].H0 << "  " << endl;
	out << endl << endl;
	out << "   2.2  误差方程系数阵： " << endl;
	out << adjObject.A << endl;
	out << "   2.3  误差方程权阵： " << endl;
	out << adjObject.P << endl;
	out << "   2.4  误差方程常数项： " << endl;
	out << adjObject.l << endl;
	out << "3. 平差结果 " << endl << endl;
	out << "   3.1  观测值改正数V： " << endl;
	out << adjObject.V << endl;
	out << "   3.2  平差单位权中误差m0：+-" << adjObject.m0 << endl << endl;;
	out << "   3.3  未知数改正数dH：" << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		out << "     " << adjObject.X(i, 0) << endl;
	out << endl;
	out << "   3.4  未知点高程及精度： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		out << "     " << Pt[i].name << "   " << Pt[i].H << "   +-" << Pt[i].mH << endl;
	out << endl << endl;
	out << "   3.5  未知点高程协方差阵： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		out << "     ";
		for (int j = fixPointsNum; j < allPointsNum; j++)
			out << adjObject.DXX(i, j) << "  ";
		out << endl;
	}
	out.close();                                        // 关闭文件
	return true;
}

/* 高程网平差函数 */
bool HeightNet::doAdj(string infilename, string outfilename)
{
	if (!fInData(infilename) || !adj(outfilename))
	{
		cout << "****************** 高程网 " << netName << " 平差失败！ ****************" << endl;
		return false;
	}
	cout << "****************** 高程网 " << netName << " 平差成功！ ****************" << endl;
	cout << "高程网平差计算数据保存文件：" << outfilename << endl << endl;
	cout << endl << endl;
	return true;
}

/* 新增：近似高程为零的高程网平差函数 */
bool HeightNet::doAdjZero(string infilename, string outfilename)
{
	if (!fInData(infilename))                           // 输入网数据
		return false;
	
	if (!setH0_Zero())                                  // 设置未知点近似高程为0（不迭代计算）
		return false;
	
	setAdj();											// 设定平差模型
	
	cout << "\n     正在进行高程网：" << netName << " 的平差计算（近似高程=0），请稍等......\n\n";
	if (!adjObject.doAdj())								// 平差计算
	{
		cout << "高程网平差计算失败！" << endl;
		return false;
	}
	
	// 未知点高程及精度计算（H = H0 + X，H0=0，所以H = X）
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		Pt[i].H = adjObject.X(i, 0);                    // H0=0，直接取改正数作为高程
		Pt[i].mH = sqrt(adjObject.DXX(i, i));           // 计算未知点高程中误差
	}
	
	//4 结果屏幕输出：
	cout << "\n      平差单位权中误差：+-" << adjObject.m0 << endl;
	cout << "\n      未知数改正数dX（即未知点高程，因H0=0）:  " << endl;
	cout << adjObject.X << endl;
	cout << "\n      未知点高程及精度 ：" << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		cout << "     " << Pt[i].name << "高程=" << Pt[i].H << "  +-" << Pt[i].mH << endl;
	cout << endl;
	
	//5 平差结果文件保存
	ofstream out(outfilename);
	if (!out)
	{
		cout << "高程网平差错误：不能打开保存文件：" << outfilename << "!" << endl;
		return false;
	}
	out.precision(8);
	
	out << "         高程网" << netName << "(近似高程设为0)平差计算   " << endl;
	out << "1. 原始数据：   " << endl << endl;
	out << "   1.1  高程网基本信息：" << endl;
	out << "     网名：" << netName << "   测段数：" << obsNum << "   总点数："
		<< allPointsNum << "  控制点数：" << fixPointsNum << "  单位权中误差：" << m0;
	if (surveyMode == 1)
		out << "  高程网类型：水准网" << endl;
	else out << "  高程网类型：三角高程网" << endl;
	out << endl << "   1.2  已知高程点：" << endl;
	for (int i = 0; i < fixPointsNum; i++)
		out << "    " << Pt[i].name << "   " << Pt[i].H << endl;
	out << endl;
	out << "   1.3  测段数据：" << endl;
	for (int i = 0; i < obsNum; i++)
		out << "    " << L[i].startp->name << "   " << L[i].endp->name << "   "
		<< L[i].h << "   " << L[i].length << endl;
	out << endl;
	out << "2. 平差数据：" << endl << endl;
	out << "   2.1  未知点近似高程（全部设为0）： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		out << "     " << Pt[i].name << "   " << Pt[i].H0 << "  " << endl;
	out << endl << endl;
	out << "   2.2  误差方程系数阵： " << endl;
	out << adjObject.A << endl;
	out << "   2.3  误差方程权阵： " << endl;
	out << adjObject.P << endl;
	out << "   2.4  误差方程常数项： " << endl;
	out << adjObject.l << endl;
	out << "3. 平差结果 " << endl << endl;
	out << "   3.1  观测值改正数V： " << endl;
	out << adjObject.V << endl;
	out << "   3.2  平差单位权中误差m0：+-" << adjObject.m0 << endl << endl;
	out << "   3.3  未知点高程（dX，因H0=0）：" << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		out << "     " << adjObject.X(i, 0) << endl;
	out << endl;
	out << "   3.4  未知点高程及精度： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
		out << "     " << Pt[i].name << "   " << Pt[i].H << "   +-" << Pt[i].mH << endl;
	out << endl << endl;
	out << "   3.5  未知点高程协方差阵： " << endl;
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		out << "     ";
		for (int j = fixPointsNum; j < allPointsNum; j++)
			out << adjObject.DXX(i, j) << "  ";
		out << endl;
	}
	out.close();
	
	cout << "****************** 高程网 " << netName << "（近似高程=0）平差成功！ ****************" << endl;
	cout << "高程网平差计算数据保存文件：" << outfilename << endl << endl;
	return true;
}