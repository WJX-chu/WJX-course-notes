#pragma once
#include "LmtCdtAdj.h"
#include <string>
#include <iomanip>
using namespace std;

/* 观测数据类 */
class ObsData
{
public:
	double length;                                      // 边长（单位:米）
	double mDir;                                        // 方向观测中误差（单位:秒）
	ObsData();
};

/* 模型拟合类 */
class ModFit
{
public:
	ModFit();
	~ModFit();
	bool fInData(string infile);					    // 文件输入数据
	void setRobust(bool t_or_f, double m1_m0 = LmtCdtAdj::getIteCdt()); // 抗差估计开关
	bool adj(string outfile);						    // 平差计算并保存结果
	bool doAdj(string infile, string outfile);          // 文件对文件平差计算
private:
	bool setAdj(Mat& A, Mat& l, int modelType);         // 设置平差模型数据
	bool calModel(int modelType, double& a, double& b, double& m0); // 模型平差
	string testName;                                    // 实验名称
	int obsNum;                                         // 观测值个数
	double a1;                                          // 模型参数
	double b1;
	double a2;
	double b2;
	double a3;
	double b3;
	double m0_1, m0_2, m0_3;                            // 单位权中误差
	ObsData* obs;                                       // 观测数据数组
	LmtCdtAdj adjModel1;                                // 模型平差对象
	LmtCdtAdj adjModel2;
	LmtCdtAdj adjModel3;
};

/* ObsData类构造函数 */
ObsData::ObsData()
{
	length = 0;
	mDir = 0;
}

/* ModFit类构造函数 */
ModFit::ModFit()
{
	obsNum = 0;
	obs = NULL;
	testName = "test";
	a1 = b1 = a2 = b2 = a3 = b3 = 0;
	m0_1 = m0_2 = m0_3 = 0;
}

/* ModFit类析构函数 */
ModFit::~ModFit()
{
	if (obs != NULL)
		delete[] obs;
	obs = NULL;
}

/* 文件输入实验数据 */
bool ModFit::fInData(string infile)
{
	if (obs != NULL)
		delete[] obs;
	obs = NULL;
	obsNum = 0;

	// 打开输入文件
	ifstream in(infile, ios::_Nocreate);
	if (!in)
	{
		cout << "ModFit::fInData()错误:数据文件 " << infile << " 不存在或无法打开！" << endl;
		return false;
	}
	in >> testName;	                            // 实验名称
	in >> obsNum;							    // 观测值个数
	obs = new ObsData[obsNum];					// 观测数据数组
	for (int i = 0; i < obsNum; i++)			// 观测数据
		in >> obs[i].length >> obs[i].mDir;
	in.close();

	// 屏幕输出输入数据
	cout << "************ 模型拟合数据文件:" << infile << " 输入数据:************" << endl;
	cout << "  实验名称:" << testName << endl;
	cout << "  观测值个数:" << obsNum << endl;
	cout << "  序号  边长/m  方向中误差″" << endl;
	for (int i = 0; i < obsNum; i++)
		cout << "  " << i + 1 << "     " << setprecision(6) << obs[i].length << "     " << obs[i].mDir << endl;
	cout << endl;
	return true;
}

/* 设置平差模型数据 */
bool ModFit::setAdj(Mat& A, Mat& l, int modelType)
{
	if (obsNum < 2)
	{
		cout << "ModFit::setAdj()错误:观测数据不足（至少需要2组数据）！" << endl;
		return false;
	}

	A.setRowsCols(obsNum, 2);						    // n×2
	l.setRowsCols(obsNum, 1);						    // n×1

	for (int i = 0; i < obsNum; i++)
	{
		double L = obs[i].length;                       // 边长
		double m = obs[i].mDir;                         // 方向观测中误差
		// 误差方程:v = a + b * f(L) - m
		A(i, 0) = 1;                                    // 系数a对应的列
		if (modelType == 1)
			A(i, 1) = 1.0 / (L * L);
		else if (modelType == 2)
			A(i, 1) = 1.0 / sqrt(L);
		else if (modelType == 3)
			A(i, 1) = 1.0 / L;
		l(i, 0) = m;                                    // 方向中误差
	}
	return true;
}

/* 计算模型的平差结果 */
bool ModFit::calModel(int modelType, double& a, double& b, double& m0)
{
	// 根据模型类型选择对应的平差对象
	LmtCdtAdj* pAdj;
	if (modelType == 1)
		pAdj = &adjModel1;
	else if (modelType == 2)
		pAdj = &adjModel2;
	else
		pAdj = &adjModel3;

	// 设置平差模型的基本参数
	pAdj->m = obsNum;                                   // 观测值个数
	pAdj->n = 2;                                        // 未知参数个数（a和b）
	pAdj->s = 0;                                        // 无限制条件
	pAdj->setMatsRowsCols(pAdj->m, pAdj->n, pAdj->s);   // 设置矩阵阶数
	Mat AA, ll;                                           // 构造误差方程系数阵A和常数项l
	setAdj(AA, ll, modelType);
	pAdj->A = AA;
	pAdj->l = ll;
	pAdj->P.setRowsCols(obsNum, obsNum);                // 设置权阵
	for (int i = 0; i < obsNum; i++)
		pAdj->P(i, i) = 1;                              // 单位权
	cout << "  正在计算模型" << modelType << " ..." << endl;
	pAdj->doAdj();										// 平差计算

	// 获取计算结果
	a = pAdj->X(0, 0);                                  // 参数a
	b = pAdj->X(1, 0);                                  // 参数b
	m0 = pAdj->m0;                                      // 单位权中误差
	return true;
}

/* 设置抗差估计 */
void ModFit::setRobust(bool t_or_f, double m1_m0)
{
	adjModel1.setRobust(t_or_f);
	adjModel2.setRobust(t_or_f);
	adjModel3.setRobust(t_or_f);
	if (t_or_f)
	{
		adjModel1.setIteCdt(m1_m0);
		adjModel2.setIteCdt(m1_m0);
		adjModel3.setIteCdt(m1_m0);
	}
}

/* 平差计算函数 */
bool ModFit::adj(string outfile)
{
	cout << "\n开始进行三种模型的平差计算..." << endl;
	// 1.三种模型计算及选优
	calModel(1, a1, b1, m0_1);
	calModel(2, a2, b2, m0_2);
	calModel(3, a3, b3, m0_3);

	int best = 1;
	double minM0 = m0_1;
	if (m0_2 < minM0)
	{
		minM0 = m0_2;
		best = 2;
	}
	if (m0_3 < minM0)
	{
		minM0 = m0_3;
		best = 3;
	}

	// 2.结果屏幕输出
	cout << "\n******************** 三种模型平差计算结果 ********************" << endl;
	cout.precision(8);
	cout << "\n模型一:F(L) = a + b/L^2" << endl;
	cout << "  参数 a = " << a1 << endl;
	cout << "  参数 b = " << b1 << endl;
	cout << "  单位权中误差 m0 = " << m0_1 << "″" << endl;
	cout << "\n模型二:F(L) = a + b/√L" << endl;
	cout << "  参数 a = " << a2 << endl;
	cout << "  参数 b = " << b2 << endl;
	cout << "  单位权中误差 m0 = " << m0_2 << "″" << endl;
	cout << "\n模型三:F(L) = a + b/L" << endl;
	cout << "  参数 a = " << a3 << endl;
	cout << "  参数 b = " << b3 << endl;
	cout << "  单位权中误差 m0 = " << m0_3 << "″" << endl;
	cout << "\n*********** 最优模型选择 ***********" << endl;
	cout << "  根据单位权中误差最小原则:" << endl;
	cout << "  模型一 m0 = " << m0_1 << "″" << endl;
	cout << "  模型二 m0 = " << m0_2 << "″" << endl;
	cout << "  模型三 m0 = " << m0_3 << "″" << endl;
	cout << "  最优模型为:模型" << best << endl;

	// 3.输出最优模型的平差改正数
	LmtCdtAdj* pBest;
	if (best == 1)
		pBest = &adjModel1;
	else if (best == 2)
		pBest = &adjModel2;
	else if (best == 3)
		pBest = &adjModel3;

	cout << "\n【最优模型（模型" << best << "）的平差改正数V】" << endl;
	cout << "  序号  观测值  拟合值      改正数" << endl;
	for (int i = 0; i < obsNum; i++)
	{
		double fitVal; // 拟合值
		double L = obs[i].length;
		if (best == 1)
			fitVal = a1 + b1 / (L * L);
		else if (best == 2)
			fitVal = a2 + b2 / sqrt(L);
		else if (best == 3)
			fitVal = a3 + b3 / L;
		cout << "  " << i + 1 << "     "
			<< obs[i].mDir << "   "
			<< fitVal << "   "
			<< pBest->V(i, 0) << endl;
	}
	cout << endl;

	// 5.结果文件保存
	ofstream out(outfile);
	if (!out)
	{
		cout << "ModFit::saveResult()错误:无法打开保存文件 " << outfile << "！" << endl;
		return false;
	}

	out.precision(10);
	if (adjModel1.getRobust())
	{
		out << "     方向观测中误差与边长关系模型拟合（抗差估计 |m1-m0|/m1<= "
			<< adjModel1.getIteCdt() << "）" << endl;
	}
	else
	{
		out << "    方向观测中误差与边长关系模型拟合（最小二乘平差）" << endl;
	}

	// 5.1原始数据
	out << "\n1. 原始数据:" << endl << endl;
	out << "   实验名称:" << testName << endl;
	out << "   观测值个数:" << obsNum << endl;
	out << "   序号  边长(m)  方向中误差(秒)" << endl;
	for (int i = 0; i < obsNum; i++)
		out << "   " << i + 1 << "       " << obs[i].length << "       " << obs[i].mDir << endl;

	// 5.2三种模型的计算结果
	out << "\n2. 三种模型平差计算结果:" << endl << endl;
	out << "   2.1 模型一:F(L) = a + b/L^2" << endl;
	out << "       参数 a = " << a1 << endl;
	out << "       参数 b = " << b1 << endl;
	out << "       单位权中误差 m0 = " << m0_1 << "″" << endl;
	out << "       参数协方差阵 DXX:" << endl;
	out << adjModel1.DXX;
	out << endl;

	out << "   2.2 模型二:F(L) = a + b/√L" << endl;
	out << "       参数 a = " << a2 << endl;
	out << "       参数 b = " << b2 << endl;
	out << "       单位权中误差 m0 = " << m0_2 << "″" << endl;
	out << "       参数协方差阵 DXX:" << endl;
	out << adjModel2.DXX;
	out << endl;

	out << "   2.3 模型三:F(L) = a + b/L" << endl;
	out << "       参数 a = " << a3 << endl;
	out << "       参数 b = " << b3 << endl;
	out << "       单位权中误差 m0 = " << m0_3 << "″" << endl;
	out << "       参数协方差阵 DXX:" << endl;
	out << adjModel3.DXX;
	out << endl;

	// 5.3最优模型选择
	out << "\n3. 最优模型选择:" << endl << endl;
	out << "   根据单位权中误差最小原则:" << endl;
	out << "   模型一 m0 = " << m0_1 << "″" << endl;
	out << "   模型二 m0 = " << m0_2 << "″" << endl;
	out << "   模型三 m0 = " << m0_3 << "″" << endl;
	out << "   最优模型为：模型" << best << endl;

	// 5.4最优模型的平差改正数
	out << "\n4. 最优模型（模型" << best << "）的平差改正数:" << endl << endl;
	out << "  序号  观测值    拟合值      改正数" << endl;
	for (int i = 0; i < obsNum; i++)
	{
		double fitVal; // 拟合值
		double L = obs[i].length;
		if (best == 1)
			fitVal = a1 + b1 / (L * L);
		else if (best == 2)
			fitVal = a2 + b2 / sqrt(L);
		else if (best == 3)
			fitVal = a3 + b3 / L;
		out << "  " << i + 1 << "       "
			<< obs[i].mDir << "     "
			<< fitVal << "     "
			<< pBest->V(i, 0) << endl;
	}
	out.close();
	return true;
}

/* 模型平差计算函数 */
bool ModFit::doAdj(string infile, string outfile)
{
	if (!fInData(infile) || !adj(outfile))
	{
		cout << "****************** 模型拟合 " << testName << " 计算失败！ ****************" << endl;
		return false;
	}
	cout << "****************** 模型拟合 " << testName << " 计算成功！ ****************" << endl;
	cout << "模型拟合计算数据保存文件:" << outfile << endl << endl;
	cout << endl << endl;
	return true;
}