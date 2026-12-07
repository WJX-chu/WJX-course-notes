#pragma once                              // 版本：VS2019（2022）
#include "Mat.h"
#include <string>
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
	LmtCdtAdj(int mm,int nn,int ss=0);    // 对m、n、s赋值，设定相关矩阵阶数
	bool fSetAdj(string fname) ;          // 文件输入计算数据
	bool kSetAdj();                       // 键盘输入计算数据
 	void setMatsRowsCols(int hang,int lie,int rr=0);  
	                                      // 设置平差矩阵阶数 	
	void setRobust(bool true_or_false);
                                          // 抗差估计开关（true_or_false=ture时抗差）
	bool getRobust();                     // 返回抗差开关当前状态
  	bool doAdj();                         // 进行平差计算（rbust=true：抗差估计）
	static void setIteCdt(double pre); 
	                                      // 设置抗差估计迭代条件(m0变化率限制条件)
	static double getIteCdt();            // 得到抗差估计迭代条件(m0变化率限制条件)
    friend ostream & operator <<(ostream &out,LmtCdtAdj & aa);  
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

/***********************************************************************************/
/***********************************************************************************/

/* 缺省的抗差估计单位权中误差变化率 */
double  LmtCdtAdj::m1_m0 = 0.05;

/* 构造函数 */
LmtCdtAdj::LmtCdtAdj()
{
    m = n = s = t = P0 = 0;               // 数据初始化
    dateflag = false;                     // 无数据
	Adjflag = false;                      // 未平差计算
    rbust = false;                        // 不抗差
	
}

/* 构造有观测值、未知数(与限制条件数)个数的平差模型 */
LmtCdtAdj::LmtCdtAdj(int obser_n, int unknown_n, int rr)
{
	dateflag = false;                          // 无数据
    Adjflag = false;                           // 未进行平差 
	rbust = false;                             // 不进行抗差估计
    setMatsRowsCols(obser_n, unknown_n, rr);   // 设置计算矩阵阶数
}

/* 设置抗差/不抗差估计 */
void LmtCdtAdj::setRobust(bool true_or_false)
{
    rbust = true_or_false;                     //=true抗差；=false非抗差
}

/* 返回抗差开关当前状态 */
bool  LmtCdtAdj::getRobust()
{
    return rbust;
}

/* 设置平差模型中主要矩阵的阶数  */
void  LmtCdtAdj::setMatsRowsCols(int Obser_n, int Unknown_n, int rr)
{
	dateflag = false;
    m = Obser_n;                          // m为观测值个数
    n = Unknown_n;                        // n为未知参数个数
    s = rr;                               // s为未知数间限制条件数
    A.setRowsCols(m, n);                  // 误差方程系数阵A
    P.setRowsCols(m, m);                  // 观测值权阵P
    QXX.setRowsCols(n, n);                // 未知数协因数QXX
    X.setRowsCols(n, 1);                  // 未知参数向量X
    l.setRowsCols(m, 1);                  // 误差方程常数项L 
    V.setRowsCols(m, 1);                  // 观测值改正数V
    DXX.setRowsCols(n, n);                // 未知数协方差阵DXX
    C.setRowsCols(s, n);                  // 限制条件矩阵C
    W.setRowsCols(s, 1);                  // 限制条件常数项W
	dateflag = true;                      // 数据有效
    Adjflag = false;	                  // 未成功平差标记
}

/* 设置抗差估计迭代条件：单位权中误差变化率 */
void  LmtCdtAdj::setIteCdt(double pre)
{
    m1_m0 = pre;
}

double  LmtCdtAdj::getIteCdt()
{
    return m1_m0;
}

/* 最小二乘平差计算 */
bool  LmtCdtAdj::LSCal()
{
    Adjflag = false;
    //1 计算法方程系数阵
    Mat AT, APA;                          // 定义A的转置矩阵、法方程系数阵
    AT = A.transpose();
    APA = AT * P * A;                     // 法方程系数阵计算
    if (!APA.isValid()) 
		return false;                     // 若APA无效，退出本函数
//2 法方程系数阵赋值
    Mat Ny(n + s), Wy(n + s, 1);          // 定义总的法方程系数阵和常数项向量
  //2.1 ATPA赋值
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            Ny(i, j) = APA(i, j);         // 构造Ny矩阵（ATPA部分）  
    //2.2 C赋值
    for (int i = n; i < n + s; i++)
        for (int j = 0; j < n; j++)
            Ny(i, j) = C(i - n, j);       // 构造Ny矩阵（C部分）
    //2.3 CT赋值
    for (int i = n; i < n + s; i++)
        for (int j = 0; j < n; j++)
            Ny(j, i) = Ny(i, j);          // 构造Ny矩阵（CT部分）
  //3 法方程阵常数项赋值    
    Mat APL = A.transpose() * P * l;      // 计算法方程常数项
    for (int i = 0; i < n; i++)
        Wy(i, 0) = APL(i, 0);             // 构造Wy向量（ATPL部分）                     
    for (int i = n; i < n + s; i++)
        Wy(i, 0) = W(i - n, 0);           // 构造Wy向量（W部分）
//4 平差计算
    Mat Ny_1 = Ny.inverse();              // 计算法方程系数阵的逆阵
    if (!Ny_1.isValid()) 
		return false;                     // 若计算逆阵失败，退出
    Mat Y = Ny_1 * Wy;                    // 解算法方程
  //从Y中提取X
    for (int i = 0; i < n; i++)
        X(i, 0) = Y(i, 0);                // 从法方程解Y中提取X
   //提取未知数协因数阵
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            QXX(i, j) = Ny_1(i, j);       // 提取QXX中前n×n的方阵
  //5 计算单位权中误差
    Mat AX = A * X;
    V = AX - l;                           // 计算观测值改正数
    Mat VPV = V.transpose() * P * V;      // 计算VTPV（阶数1×1）
    if (!VPV.isValid()) 
		return false;                     // 判断VPV的有效性
    double cc = VPV(0, 0);                // 得到VTPV的值
    P0 = 0;                               // 权为零的观测值个数
    for (int i = 0; i < m; i++)
        if (P(i, i) == 1E-12) P0++;       // 统计(抗差估计后)权为零的观测值数
    t = m - P0 - (n - s);                 // 0权不真为0，为0可能导致平差失败
    if (t < 1 || cc < 0)                  // 不满足计算条件
		return false;
    this->m0 = sqrt(cc / t);              // 计算单位权中误差
//6 计算未知数协方差矩阵
    DXX = m0 * m0 * QXX;                  // 未知数协方差阵
    return Adjflag = true;                // 平差计算成功
}

/* 抗差估计计算 */
bool  LmtCdtAdj::robust()
{
    // 1.最小二乘平差
    if (!LSCal()) 
		return false;                     // 首先进行一次间接平差
    double m1;                            // m1为上次平差计算的单位权中误差
    double m0_V;                          // 相邻两次平差的单位权中误差变化率  
    double* K = new double[m];            // 定义权因子数组
    do
    {
        m1 = m0;                          // 保存上次平差的单位权中误差
// 2.等价权处理
        Mat DVV = P.inverse() - A * QXX * A.transpose();  // 计算改正数的协因数阵   
        DVV = m0 * m0 * DVV;                              // 计算改正数的协方差阵
        for (int i = 0; i < m; i++)                       // 对所有观测值进行计算
        {
            double fV = fabs(V(i, 0));                    // 观测值改正数
            double dV = sqrt(DVV(i, i));                  // 计算观测值中误差
            if (fV > 2.5 * dV) 
				K[i] = 0;                                 // 粗差观测值的权因子设置为0
            else if (fV <= 2.5 * dV && fV > 1.5 * dV)
                K[i] = 1.0 / fV * 1.5 * dV;               // 改正数较大的观测值的权因子
            else  
				K[i] = 1.0;                               // 改正数小的权不变
        }
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < m; j++)
                P(i, j) *= sqrt(K[i] * K[j]);             // 计算权阵非主元位置元素
            if (P(i, i) == 0) 
				P(i, i) = 1E-12;                          // 0权处理（0可能平差失败）
        }
        if (!LSCal())
			return false;                                 // 再次进行最小二乘平差       
        m0_V = fabs(m1 - m0) / m0;                        // 计算单位权中误差变化率
    } while (m0_V > m1_m0);                               // 不满足结束迭代条件
    delete[]K;   
	K = NULL;                                             // 删除权因子动态数组 
  //3 计算未知数协方差矩阵 
    DXX = m0 * m0 * QXX;                                  // 更新未知数协方差阵
    return Adjflag = true;
}

/* 平差计算 */
bool  LmtCdtAdj::doAdj()
{
	if (!dateflag)
	{
		cout << "LmtCdtAdj::doAdj()错误，无有效平差模型数据！" << endl;
		Adjflag = false;
		return false;
	}
	if (rbust)                                            // 抗差开关打开                                
    {
        cout << "    ... 抗差估计计算:|m0-m1|/m1<=" << m1_m0 << " ..." << endl;
        return robust();                                  // 若抗差，进行抗差估计
    }
	else                                                  // 抗差开关关闭
	{
        cout << "    ...... 最小二乘平差计算 ......" << endl;
        return LSCal(); 
	}                                                     // 否则，做最小二乘平差
}

/* 键盘输入平差数据函数 */
bool  LmtCdtAdj::kSetAdj()
{
	dateflag = false;                        // 无数据
    cout << "  平差计算模型为：V=AX-L  P" << endl;
    cout << "  平差项目名:   ";
    cin >> name;
    cout << endl;
    cout << "  观测值个数:   ";
    cin >> this->m;
    cout << endl;
    cout << "  未知数个数:   ";
    cin >> n;
    cout << "  限制条件数:   ";
    cin >> s;
    cout << endl;
    setMatsRowsCols(m, n, s);
    cout << "  误差方程系数阵A[" << m << "][" << n << "]：  " << endl;
    cin >> A;
    cout << "  观测值权阵 P[" << m << "][" << m << "]：" << endl;
    cin >> P;
    cout << "  误差方程常数项L[" << m << "]：" << endl;
    cin >> l;
    if (s > 0)
    {
        cout << "  限制条件矩阵 C[" << s << "][" << n << "]：" << endl;
        cin >> C;
        cout << "  限制条件常数项 W[" << s << "][" << 1 << "]：" << endl;
        cin >> W;
    }
	return dateflag = true;
}

/* 文件输入平差项目数据 */
bool  LmtCdtAdj::fSetAdj(string filename)
{
	dateflag = false;                        // 无数据       
    //0 建立文件流，打开数据文件name
    ifstream in(filename, ios::_Nocreate);
    if (!in) 
		return false;
    //1 输入平差项目名    
    in >> name;
    //2 输入观测值个数  
    in >> m;
    //3 输入未知数个数 
    in >> n;
    //4 输入限制条件个数 
    in >> s;
    //5 设置相关矩阵行列数    
    setMatsRowsCols(m, n, s);
    //6 输入误差方程系数阵A[m][n]
    in >> A;
    //7 输入误差方程权阵P[m][m]
    in >> P;
    //8 输入误差方程常数项L[m][1]
    in >> l;
    //9 输入限制条件矩阵C[s][n]
    in >> C;
    //10 输入误差方程常数项L[m][1]
    in >> W;
    in.close();
	return dateflag = true;                        // 有数据
}

/*重载插入运算符*/
 ostream & operator <<(ostream &out, LmtCdtAdj & aa)
 {
	 if (!aa.dateflag)                             // 无数据，不输出
		 return out;
	 out << endl << "1、平差计算输入数据：" << endl;
	 out << "   1、1 平差项目名 ：" << aa.name << endl << endl;
	 out << "   1、2 误差方程系数矩阵A：" << endl;
	 out << aa.A;
	 out << endl << "   1、3 观测值权矩阵P：" << endl;
	 out << aa.P;
	 out << endl << "   1、4 常数项L：" << endl;
	 out << aa.l;
	 if (aa.s>0)
	 {
		 out << endl << "   1、5 限制条件数：" << aa.s << endl;
		 out << endl << "   1、6 限制条件矩阵C：" << endl;
		 out << aa.C;
		 out << endl << "   1、7 限制条件常数项向量W：" << endl;
		 out << aa.W;
	 }
	 if(aa.Adjflag)                          // 若平差计算成功，输出结果
	 {
	     out << endl << "2、平差计算结果：" << endl;
	     out << endl << endl << "   2、1 观测值改正数V：" << endl;
	     out << aa.V;
	     out << endl << "    2、2 未知数解X：" << endl;
	     out << aa.X;
	     out << endl << "   2、3 单位权中误差：+-" << aa.m0 << endl;
	     out << endl << "   2、4 未知数协方差阵DXX：" << endl;
	     out << aa.DXX;
	 }
	 return out;
 }
 
/* 平幕显示平差项目 */
void  LmtCdtAdj::dispAdj()
{
	cout << *this << endl;;
}

/* 向文件输出平差项目 */
bool  LmtCdtAdj::fOutAdj(string filename)
{
    ofstream on(name, ios::out);          // 建立文件流，打开/建立name文件        
    if (!on) 
		return false;
    on.precision(10);                     // 保留10位有效数字
    on<<*this<<endl;
    on.close();                           // 关闭输出文件
    return true;
}
/***********************************************************************************/
