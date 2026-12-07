#pragma once                              // 版本：VS2019（2022）
#include"Mat.h"
#include<string>
using namespace std;

/* 附有限制条件的间接平差类(+抗差估计) */
class LmtCdtAdj
{
public:/*平差模型：           V=AX-l  P
							  CX=W
		 平差模型矩阵与阶数：A[m][n], P[m][m], l[m][1],C[s][n],W[s][1]
		 注：当限制条件数s=0时，简化为间接平差（+抗差估计）*/
		 //输入数据和矩阵（当限制条件数s>0时，需要输入限制条件矩阵C及常数项向量W）
	string name;                          // 平差项目名
	int m;                                // 观测值数
	int n;                                // 未知参数X的个数
	int s;                                // 未知参数间的限制条件数
	Mat A;                                // 误差方程系数阵，阶数：m×n       
	Mat P;                                // 观测值权阵，阶数：m×m 
	Mat l;                                // 误差方程常数项向量，阶数：m×1 
	Mat C;                                // 限制条件系数阵，阶数：s×n
	Mat W;                                // 限制条件常数项向量，阶数：s×1
	//计算结果数据和矩阵
	Mat X;                                // 未知参数向量，阶数：n×1
	Mat V;                                // 观测值改正数向量，阶数：m×1
	Mat QXX;                              // 未知参数协因数阵，阶数：n×n 
	Mat DXX;                              // 未知参数协方差阵，阶数：n×n
	double m0;                            // 平差单位权中误差
	//公有成员函数
	LmtCdtAdj();                          // 构造函数（不确定m、n和s的值）
	LmtCdtAdj(int mm, int nn, int ss = 0);// 对m、n、s赋值，设定相关矩阵阶数
	bool fSetAdj(string fname);           // 文件输入计算数据
	bool kSetAdj();                       // 键盘输入计算数据
	void setMatsRowsCols(int hang, int lie, int rr = 0);
	// 设置平差矩阵阶数 	
	void setRobust(bool true_or_false);
	// 抗差估计开关（true_or_false=ture时抗差）
	bool getRobust();                     // 返回抗差开关当前状态
	bool doAdj();                         // 进行平差计算（rbust=true：抗差估计）
	static void setIteCdt(double pre);
	// 设置抗差估计迭代条件(m0变化率限制条件)
	static double getIteCdt();            // 得到抗差估计迭代条件(m0变化率限制条件)
	friend ostream& operator <<(ostream& out, LmtCdtAdj& aa);
	// 重载插入运算符<<
	void dispAdj();                       // 屏幕输出平差计算结果
	bool fOutAdj(string fname);           // 文件输出平差计算结果
private:
	int P0;                               // 抗差估计之后，权为0的观测值数
	int t;                                // 多余观测数
	bool dateflag;                        // 数据输入成功=true，否则=false
	bool Adjflag;                         // 平差成功=true；未平差/平差失败=false
	bool rbust;                           // 抗差估计开关：=true抗差；=false不抗差
	static double m1_m0;                  // 抗差迭代终止条件:单位权中误差变化率
	bool LSCal();                         // 最小二乘平差（s=0时为间接平差）
	bool robust();                        // 抗差估计（需要调用 LSCal()函数）
};