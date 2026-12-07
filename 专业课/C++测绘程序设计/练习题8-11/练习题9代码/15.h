#pragma once                               // 版本：VS2019（2022）
#include "LmtCdtAdj.h"                     // 包含平差类 
#include "Angle.h"                         // 包含角度类
#include <string>                          // 包含C++字符串类
using namespace std;

/* 平面点类定义 */
class PlaneNetPoint {
public:
	string name;                               // 点名
	double X;                                  // x坐标(/m)
	double Y;                                  // y坐标(/m)
	double X0;                                 // x坐标近似值(/m)
	double Y0;                                 // y坐标近似值(/m)
	double mX;                                 // x坐标中误差(/m)
	double mY;                                 // y坐标中误差(/m)
	double mp;                                 // 点位中误差(/m)
	double E;                                  // 误差椭圆长半轴(/m) 
	double F;                                  // 误差椭圆短半轴(/m)
	Angle  T;                                  // 误差椭圆长半轴方位角  
	Mat  DXY;                                  // 点位协方差阵
	bool fixed;                                // 是否已知控制点（控制点=true;未知点=false）
	int i;                                     // 点号
	PlaneNetPoint();                       // 构造函数
	bool operator == (PlaneNetPoint& a);       // 以点名判断两个点是否相同
	void operator = (const PlaneNetPoint& a);  // 点赋值操作符
};

/* 平面网观测值类 */
class PlaneNetObser {                       // 间接平差对每个观测值列一个误差方程
public:
	PlaneNetObser();
	void calA0dist0();			       // 利用近似坐标计算的近似坐标方位角与边长(形成A与l)
	PlaneNetPoint* startp;               // 起点指针（指向平面网中的具体点）
	PlaneNetPoint* endp;                 // 终点指针（指向平面网中的具体点）
	double dist;                         // 边长观测值（/m,当style=2、4时使用）
	double dist0;                        // 观测边的近似边长（/m,列方程时用近似坐标计算）
	Angle angle;                         // 方向观测值（当style=1时使用）
	Angle A;                             // 观测边的坐标方位角（当style=3时使用）
	Angle A0;                            // 观测边的近似坐标方位角（列方程时用近似坐标计算） 
	int i;                               // 在测站中的观测值序号
	int sti;                             // 所属测站在控制网中的测站序号
	int Ang_sti;                         // 具有方向观测值的测站号(测站起始方位角)
	double mL;                           // 观测中误差（方向/弧度，边长/米）
	int style;                           // 观测值类型:方向观测值=1；边长观测值=2；
	// 固定方位角=3；固定边长=4（用于列限制条件）
	void operator = (PlaneNetObser& a);  // 观测值之间赋值
};

/* 平面网的边类, 用于计算平差后含未知点的边的信息与相对误差椭圆数据*/
class Side {
public:
	PlaneNetPoint st;                     // 边的起点
	PlaneNetPoint ed;                     // 边的终点
	Angle A;                              // 平差后的坐标方位角
	Angle MA;                             // 坐标方位角中误差
	double S = 0;                           // 平差后的边长(/m)
	double MS = 0;                          // 边长中误差(/m)
	double sMS = 0;                         // 边长相对误差
	double E = 0;                           // 相对误差椭圆长半轴(/m)
	double F = 0;                           // 相对误差椭圆短半轴(/m)
	Angle T;                              // 相对误差椭圆长半轴坐标方位角
	void calAS();					       // 计算平差后的长度与坐标方位角
};

/* 平面网测站类 */
class Station {
public:
	void calA0();					       // 推算本测站方向观测值的近似坐标方位角
	PlaneNetPoint* stp;                  // 测站点指针（指向平面网中的具体点）
	int obsNum;                          // 测站的观测值总数　
	int sideNum;                         // 边长观测值个数
	int aglNum;                          // 方向观测值个数
	PlaneNetObser** obsPt;               // 测站观测值指针数组（指向平面网中的观测值）
	PlaneNetObser* obs;                  // 测站观测值数组（用于输入本测站的观测值）
	int i;                               // 测站在网中的序号 
	Station();                           // 构造函数
	Station(const Station& A);           // 拷贝构造函数
	~Station();                          // 析构函数
};

/* 平面网类定义
   三角网、边角网、测边网、导线网等平面控制网平差计算
*/
class PlaneNet
{
public:												     		// 公有成员函数声明
	PlaneNet();												// 构造函数
	~PlaneNet();												// 析构函数
	Angle mo();												// 方向观测值精度估算
	void setRobust(bool, double = LmtCdtAdj::getIteCdt());		// 抗差估计开关
	static void setCalPrecision(double Pre);					// 设置坐标计算精度/m 
	bool doAdj(string infile, string outfile);				    // 平面网文件平差
	static double calPrecision;								// 坐标计算精度
	bool dateflag;                                            // 输入数据标志，已输入=true，否则=false
	bool flag;                                                // 是否完成平差计算
	friend ostream& operator <<(ostream& out, PlaneNet& A);   // 为XYnet重载插入符，进行数据输出
private:														// 私有成员函数声明
	bool  fInData(string fname);								// 从文件输入平面网数据  
	bool  setX0Y0();											// 未知点近似坐标综合计算
	void  setAdj();											// 设置平差对象adjObject矩阵A、P、L、C、W    
	bool  doSingleAdj();										// 单次的平差计算
	bool  saveResultFile(string outfile);					    // 平差结果的文件保存
	bool  calXY0By2Dist(PlaneNetObser& a, PlaneNetObser& b);						// 两边长交会计算近似坐标
	bool  calXY0By2AngDist0(PlaneNetObser& a1, PlaneNetObser& a2);					// 边角后方交会计算近似坐标
	bool  calXY0By2A0(PlaneNetObser& a1, PlaneNetObser& a2);						// 两近似方位角交会计算近似坐标
	bool  calXY0By3Dist(PlaneNetObser& a, PlaneNetObser& b, PlaneNetObser& c);		// 三边长交会计算近似坐标
	bool  calXY0ByResection(PlaneNetObser& a, PlaneNetObser& b, PlaneNetObser& c);  // 角度后方交会计算近似坐标
	bool  calXY0ByNoDirSides();													// 无定向导线法计算近似坐标    
	bool  calDist0ByCos(PlaneNetObser& a1, PlaneNetObser& a2);                    // 用余弦定理计算近似边长
	bool  directCalXY0(PlaneNetObser& a);											// 坐标正算法计算近似坐标
	void  calStationsA0();														// 逐测站推算近似坐标方位角                
	PlaneNetPoint  backClock(PlaneNetPoint& A, PlaneNetPoint& B, double d1, double d2);
	// 逆时针排列两边长交会计算近似坐标
	bool  isSameSide(PlaneNetObser& a, PlaneNetObser& b);							// 判断两个观测值是否在同一条边上
	Angle  calAlp(PlaneNetPoint& a, PlaneNetPoint& b);							// 计算坐标方位角/近似坐标方位角
	double calDist(PlaneNetPoint& a, PlaneNetPoint& b);							// 计算边长/近似边长
	int findPointNo(string P_name);												// 输入点名，返回控制网中对应的点号
	// 平面网数据成员声明
	string  netName;                   // 网名
	int      allPointsNum;             // 总点数（已知点+未知点）
	int      fixPointsNum;             // 已知控制点数
	int      stationsNum;              // 测站个数
	int      angStationsNum;           // 具有方向观测值的测站个数(起始方位角)
	int      obsNum;                   // 观测值总数（不包含固定数据个数）
	int      fixDisNum;                // 固定边长的个数
	int      fixAlpNum;                // 固定方位角的个数
	int      angleNum;                 // 方向观测值总数
	int      sideNum;                  // 边长观测值总数
	int      N;                        // 已输入名字的点个数
	double   mAngle;                   // 验前方向观测值中误差(/″)
	double   mSA;                      // 边长中误差加常数(/m)
	double   mSB;                      // 边长中误差乘常数(/ppm)
	PlaneNetPoint* Pt;                // 平面点动态数组
	PlaneNetObser* L;                 // 观测值动态数组
	Station* st;                      // 测站动态数组 
	LmtCdtAdj   adjObject;             // 平差子对象
	Angle    m0Estimate;               // 估算的方向观测中误差
	double   m0;                       // 输入单位权中误差（方向或1km的长度中误差）
	Side* LL;                       // 不同点间相对精度计算的边数组
	int      LL_n = 0;                 // 包含未知点的相对边个数
	Mat      AQAT;                     // 观测值协方差矩阵
};

/***********************************************************************************/
/***********************************************************************************/

/* PlaneNetPoint构造函数 */
PlaneNetPoint::PlaneNetPoint()
{
	X = Y = X0 = Y0 = mX = mY = mp = E = F = T = UNK;           // 点的数据初始化为未知
	DXY.setRowsCols(2, 2);                                      // 点位协方差阵阶数2×2
	fixed = false;												// 初始化为未知点
	i = 0;
}

/* 对点的"=="的重载 */
bool PlaneNetPoint::operator == (PlaneNetPoint& a)              // 判断两个点是否相同
{
	if (name == a.name)
		return true;                                            // 点名相同为同一点
	else
		return false;                                           // 否则，不是同一点
}

/* 对点的"="的重载 */
void PlaneNetPoint::operator = (const PlaneNetPoint& a)         // 判断两个点是否相同
{
	name = a.name;
	X = a.X;
	Y = a.Y;
	X0 = a.X0;
	Y0 = a.Y0;
	mX = a.mX;
	mY = a.mY;
	mp = a.mp;
	E = a.E;
	F = a.F;
	T = a.T;
	DXY = a.DXY;
	fixed = a.fixed;
	i = a.i;
}

/* PlaneNetObser类构造函数 */
PlaneNetObser::PlaneNetObser()                           // 观测值的初始化
{
	A = A0 = angle = dist = dist0 = mL = UNK;            // 观测值与近似值全部初始化为未知
	Ang_sti = -1000000;                                  // 无含有方向观测值的测站号     
	style = i = sti = 0;
	angle.secDigitNum = 4;                               // 方向观测值的秒输出4位数字
	startp = NULL;                                       // 起点指针
	endp = NULL;                                         // 终点指针
}

/* 用近似坐标计算近似边长和近似方位角 */
void PlaneNetObser::calA0dist0()
{
	if (startp->X0 == UNK || endp->X0 == UNK)
		return;	                                         // 若端点近似坐标未知，退出
	double dx = endp->X0 - startp->X0;
	double dy = endp->Y0 - startp->Y0;                   // 计算坐标增量
	dist0 = sqrt(dx * dx + dy * dy);                     // 计算近似边长
	A0 = acos(dx / dist0);                               // 计算近似坐标方位角
	if (dy < 0)
		A0 = 2.0 * PI - A0;
}

/* 观测值赋值 */
void PlaneNetObser::operator =(PlaneNetObser& a)
{                                                        // 对所有成员变量对应赋值
	startp = a.startp;
	endp = a.endp;
	A = a.A;
	A0 = a.A0;
	Ang_sti = a.Ang_sti;
	angle = a.angle;
	dist = a.dist;
	dist0 = a.dist0;
	i = a.i;
	sti = a.sti;
	style = a.style;
	mL = a.mL;
}

/* 计算平差后边的长度与坐标方位角 */
void Side::calAS()
{
	if (st.X == UNK || ed.X == UNK)
		return;                                             // 若起点或终点坐标未知，不计算
	double dx = ed.X - st.X;                         // 计算坐标增量dx
	double dy = ed.Y - st.Y;
	S = sqrt(dx * dx + dy * dy);                   // 计算平差后的边长
	if (S < 1E-12)
		S = UNK;                                         // 若小于10的负12次方，赋值为未知
	A = acos((ed.X - st.X) / S);                     // 利用反余弦函数计算坐标方位角
	if (dy < 0.0)						 // 若坐标方位角在3、4象限
		A = 2.0 * PI - A;                              // 计算在3、4象限的坐标方位角
}

Station::~Station()
{
	delete[] obsPt;                                        // 释放观测值指针动态数组
	obsPt = NULL;
}

Station::Station()
{
	obsNum = sideNum = aglNum = i = 0;
	stp = NULL;
	obsPt = NULL;
	obs = NULL;
}

Station::Station(const Station& A)
{
	this->obsNum = A.obsNum;
	this->sideNum = A.sideNum;
	this->aglNum = A.aglNum;
	this->i = A.i;
	this->stp = A.stp;
	this->obsPt = new PlaneNetObser * [this->obsNum];
	for (int i = 0; i < this->obsNum; i++)
		this->obsPt[i] = A.obsPt[i];
	obs = NULL;
}
/* 推算测站方向观测值的近似坐标方位角 */
void Station::calA0()
{
	if (aglNum == 0)
		return;                                      // 若无方向观测，不进行计算
	bool need = false;                               // 本测站是否需要计算 
	for (int i = 0; i < obsNum; i++)
		if (obsPt[i]->style == 1 && obsPt[i]->A0 == UNK)
		{
			need = true;                             // 有近似方位角未知，需要
			break;
		}
	if (!need)
		return;                                      // 若不需要计算，退出
	Angle Z0;                                        // 测站起始方向方位角近似值
	bool flag = false;                               // 本测站可推算方位角的标志
	for (int j = 0; j < obsNum; j++)
		if (obsPt[j]->A0 != UNK && obsPt[j]->style == 1)
		{                                            // 若存在方向观测值具有近似方位角
			Z0 = obsPt[j]->angle - obsPt[j]->A0;     // 计算测站起始方向近似方位角
			if (Z0 < 0) Z0 = Z0 + 2 * PI;            // 若为负，加2π
			flag = true;                             // 本测站可推算近似坐标方位角
			break;
		}
	if (!flag)
		return;								         // 若不能推算近似方位角，退出
	for (int k = 0; k < obsNum; k++)				 // 本测站近似坐标方位角推算
		if (obsPt[k]->A0 == UNK && obsPt[k]->style == 1)
		{                                            // 推算方向观测值的近似方位角
			if (obsPt[k]->angle - Z0 >= 0)
				obsPt[k]->A0 = obsPt[k]->angle - Z0;
			else                                     // 对计算近似方位角为负的处理
				obsPt[k]->A0 = obsPt[k]->angle - Z0 + 2.0 * PI;
		}
}

/* 平面网平差计算坐标差的迭代限差 */
double PlaneNet::calPrecision = 0.00001;

/* 计算两个点间的坐标方位角
   利用反余弦函数计算a点到b点的坐标方位角
*/
Angle PlaneNet::calAlp(PlaneNetPoint& a, PlaneNetPoint& b)
{
	double d = calDist(a, b);
	if (d == UNK)                                  // 两点间距离为零，不能计算方位角
		return UNK;
	if (a.X != UNK && b.X != UNK)                  // 用坐标计算坐标方位角
	{
		double t = acos((b.X - a.X) / d);
		if (b.Y - a.Y < 0.0)
			t = 2.0 * PI - t;                      // 返回弧度值
		return t;
	}
	else if (a.X0 != UNK && b.X0 != UNK)           // 用近似坐标计算近似坐标方位角
	{
		double t = acos((b.X0 - a.X0) / d);
		if (b.Y0 - a.Y0 < 0.0)
			t = 2.0 * PI - t;                      // 返回弧度值
		return t;
	}
	else return UNK;							   // 不可计算（注意返回数据正确性）
}

/* 计算两个点间的边长 */
double PlaneNet::calDist(PlaneNetPoint& a, PlaneNetPoint& b)
{
	if (a.X != UNK && b.X != UNK)                                  // 若坐标已知，用坐标计算(优先)
		return sqrt((b.X - a.X) * (b.X - a.X) + (b.Y - a.Y) * (b.Y - a.Y));
	else if (a.X0 != UNK && b.X0 != UNK)                           // 若近似坐标已知，用近似坐标计算
		return sqrt((b.X0 - a.X0) * (b.X0 - a.X0) + (b.Y0 - a.Y0) * (b.Y0 - a.Y0));
	else
		return UNK;                                                // 不能计算
}

/* PlaneNet类构造函数 */
PlaneNet::PlaneNet()
{
	angStationsNum = allPointsNum = stationsNum = obsNum = 0;		// 整数成员变量赋值为0
	m0Estimate = UNK;												// 用mo()估算的方向观测精度
	m0Estimate.secDigitNum = 4;										// m0Estimate输出秒用四位数字                      
	flag = dateflag = false;                                        // 无数据、未计算
}

/* PlaneNet类析构函数 */
PlaneNet::~PlaneNet()
{
	if (stationsNum)
	{
		delete[] st;
		st = NULL;						                            // 删除测站数组
	}
	if (allPointsNum)
	{
		delete[] Pt;
		Pt = NULL;					                                // 删除平面点数组
	}
	if (obsNum)
	{
		delete[] L;
		L = NULL;						                            // 删除观测值数组
	}
}

/* 设置迭代计算坐标计算精度要求 */
void PlaneNet::setCalPrecision(double Pre)
{
	calPrecision = Pre;												// 平面网迭代计算坐标精度 
}

/* 平面网数据文件输入 */
bool PlaneNet::fInData(string fname)
{
	dateflag = false;                               // 数据未输入
	if (stationsNum)								// 若有已定义动态数组则先删除
	{
		for (int i = 0; i < stationsNum; i++)
			if (st[i].obsNum)
				st[i].~Station();		            // 删除每个测站的观测值指针数组obs
		delete[] st;
		st = NULL;						            // 删除测站数组
	}
	if (allPointsNum)
	{
		delete[] Pt;
		Pt = NULL;                                  // 删除已定义平面点数组
	}
	if (obsNum)
	{
		delete[] L;
		L = NULL;                                   // 删除已定义观测值数组
	}
	stationsNum = allPointsNum = obsNum = 0;        // 排除多余释放动态数组导致的错误
	ifstream in(fname, ios::_Nocreate);				// 创建输入文件流,打开数据文件fname
	angleNum = 0;									// 方向观测值个数清零 
	sideNum = 0;									// 边长观测值个数清零
	obsNum = N = 0;                                 // 观测值总数与已输入名字的点数清零
	angStationsNum = 0;								// 具有方向观测值的测站数清零
	if (!in)										// 若不能打开文件
	{
		cout << "平面网平差错误: 输入数据文件：" << fname << "不存在!" << endl;
		return false;
	}
	// 1 输入网的基本信息
	in >> netName;                                // 输入网名      
	in >> allPointsNum;                           // 输入总点数
	in >> fixPointsNum;	                          // 输入已知控制点数
	in >> stationsNum;                            // 输入测站数
	in >> fixDisNum;                              // 输入固定边长数
	in >> fixAlpNum;                              // 输入固定方位角数
	in >> mAngle;                                 // 输入方向观测中误差（″）
	mAngle /= RHO;                                // 将mAngle化为弧度值                 
	in >> mSA;                                    // 输入边长测量中误差加常数（m）
	in >> mSB;                                    // 输入边长测量中误差乘常数（ppm）
	Pt = new PlaneNetPoint[allPointsNum];         // 定义平面点动态数组
	st = new Station[stationsNum];                // 定义测站动态数组
	// 2输入已知控制点信息	
	for (int i = 0; i < fixPointsNum; i++)
	{
		in >> Pt[i].name >> Pt[i].X >> Pt[i].Y;   // 输入已知点点名、X与Y坐标
		Pt[i].fixed = true;                       // 已知点标记
		Pt[i].X0 = Pt[i].X;
		Pt[i].Y0 = Pt[i].Y;                       // 对近似坐标赋值   
		Pt[i].mX = Pt[i].mY = 0;                  // 坐标中误差为0
		Pt[i].i = i;                              // 已知控制点编号，从0到fixPointsNum-1
		N++;									  // 已输入名字的点数
	}
	// 3 设置未知点的相关信息（名字在后面数据输入过程中逐步输入）  
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		Pt[i].fixed = false;                      // 未知点标记
		Pt[i].i = i;                              // 未知点编号,从fixPointsNum到allPointsNum-1
	}
	// 4 输入测站及测站观测值
	string Pname;								  // 定义局部变量，用于输入点名
	for (int i = 0; i < stationsNum; i++)
	{
		bool Angle_flag = false;                  // 先假设本测站不存在方向观测值 
		// 4-1 输入测站点信息		 
		in >> Pname;                              // 输入本测站的测站点名
		int nn = findPointNo(Pname);              // 得到点名对应的点号
		if (nn >= 0)                              // 若返回点号有效
			st[i].stp = &(Pt[nn]);
		else                                      // 若返回点号错误，说明点名错误
		{
			cout << "XYnet::F_in_XYnet()错误:输入测站点点名错误！" << endl;
			return false;
		}
		in >> st[i].obsNum;								  // 输入本测站的观测值个数
		st[i].obs = new PlaneNetObser[st[i].obsNum];      // 定义本测站观测值动态数组
		st[i].obsPt = new PlaneNetObser * [st[i].obsNum]; // 定义本测站观测值指针数组
		st[i].aglNum = 0;								  // 测站方向观测值个数清零
		st[i].sideNum = 0;								  // 测站边长观测值个数清零 
		st[i].i = i;									  // 设置在控制网中的测站号
		// 4-2 输入本站观测值
		for (int j = 0; j < st[i].obsNum; j++)
		{
			st[i].obs[j].startp = st[i].stp;			 // 观测值的起点均为测站点
			in >> Pname;								 // 输入照准点名    
			int nn = findPointNo(Pname);				 // 得到点名对应的点号
			if (nn >= 0)
				st[i].obs[j].endp = &(Pt[nn]);           // 若返回点号有效，终点指向该点
			else										 // 返回点号无效
			{
				cout << "XYnet::F_in_XYnet()错误:输入测站观测值照准点名错误！" << endl;
				return false;
			}
			in >> st[i].obs[j].style;					// 输入观测值类型（1为方向，2为边长）
			st[i].obs[j].A = st[i].obs[j].A0 = UNK;     // 方位角与近似方位角未知
			if (st[i].obs[j].style == 1)				// 若为方向观测值
			{
				in >> st[i].obs[j].angle;				// 输入方向观测值
				Angle_flag = true;						// 标记本测站具有方向观测值
				angleNum++;								// 统计全网方向观测值个数
				st[i].aglNum++;							// 统计本测站方向观测值个数
				st[i].obs[j].Ang_sti = angStationsNum;	// 有方向观测值的测站号
				st[i].obs[j].mL = mAngle;				// 方向观测中误差赋值
			}
			else if (st[i].obs[j].style == 2)			// 若为边长观测值
			{
				in >> st[i].obs[j].dist;				// 输入边长观测值
				sideNum++;								// 统计全网边长观测数
				st[i].sideNum++;						// 统计测站边长观测数
				st[i].obs[j].dist0 = st[i].obs[j].dist;
				st[i].obs[j].mL = setFloat((mSA + mSB * (1E-6) * st[i].obs[j].dist), 6);
			}
			else
			{
				cout << "平面网平差数据输入文件错误：输入观测值类型错误！(观测值类型=1/2)" << endl;
				return false;
			}
			st[i].obs[j].i = j;						    // 观测值在所属测站的序号
			st[i].obs[j].sti = i;						// 观测值所属测站在网中编号
		}
		obsNum += st[i].obsNum;							// 统计网中观测值个数
		if (Angle_flag)
			angStationsNum++;				            // 统计具有方向观测值的测站数
	}
	L = new PlaneNetObser[obsNum + fixDisNum + fixAlpNum];
	// 平面网观测值数组(包含固定边长与方位角)
// 5 测站观测值保存到网的观测值数组中
	int obn = 0;										// 全网观测值编号
	for (int i = 0; i < stationsNum; i++)
	{
		for (int j = 0; j < st[i].obsNum; j++)
		{
			L[obn] = st[i].obs[j];						// 保存每个测站的观测值
			st[i].obsPt[j] = &(L[obn]);					// 测站观测值指针指向网中观测值
			obn++;
		}
		delete[] st[i].obs;								// 删除测站观测值数组               
		st[i].obs = NULL;
	}

	int InfixDisN = 0;                                    // 输入固定边长个数 
	int InfixAfaN = 0;                                    // 输入固定方位角数
	// 6 固定边长与固定方位角输入（固定数据也保存在观测值数组之中）
	for (int i = obsNum; i < obsNum + fixDisNum + fixAlpNum; i++)
	{
		in >> Pname;									// 输入起点名
		int nn = findPointNo(Pname);					// 得到对应的点号
		if (nn >= 0)
			L[i].startp = &(Pt[nn]);					// 起点指向具体点
		else
		{
			cout << "XYnet::F_in_XYnet()错误:输入固定数据起点点名错误！" << endl;
			return false;
		}
		in >> Pname;									// 输入终点名
		nn = findPointNo(Pname);						// 得到对应的点号
		if (nn >= 0)
			L[i].endp = &(Pt[nn]);				        // 终点指向具体点
		else
		{
			cout << "XYnet::F_in_XYnet()错误:输入固定数据终点点名错误！" << endl;
			return false;
		}
		in >> L[i].style;								// 3为固定方位角，4为固定边长
		if (L[i].style != 3 && L[i].style != 4)			// 不满足固定数据类型要求
		{
			cout << "XYnet::F_in_XYnet()错误:输入固定数据类型错误！" << endl;
			return false;
		}
		else if (L[i].style == 4)                       // 固定边长
		{
			in >> L[i].dist;					        // 输入固定边长
			L[i].dist0 = L[i].dist;                     // 对近似边长赋值               
			L[i].A = L[i].A0 = UNK;
			L[i].angle = UNK;
			L[i].i = i - obsNum;                        // 固定数据编号（独立编号）
			InfixDisN++;                                // 计算输入固定边长个数
		}
		else									        // 固定方位角
		{
			in >> L[i].A;						        // 输入固定方位角
			L[i].A0 = L[i].A;                           // 近似坐标方位角赋值
			L[i].dist = UNK;
			L[i].dist0 = UNK;
			L[i].angle = UNK;
			L[i].i = i - obsNum;                        // 固定数据编号（独立编号）
			InfixAfaN++;                                // 计算固定方位角输入个数
		}
	}
	in.close();                                         // 关闭输入数据文件
	//检查输入点个数
	if (N != allPointsNum)                              // 输入的点数与基本信息不符
	{
		cout << "平面网平差" << fname << " 数据输入错误: 网的总点数与输入点数不同!" << endl;
		return false;
	}
	//检查固定数据个数
	if (InfixAfaN != fixAlpNum)
	{
		cout << "平面网平差数据输入错误：文件输入已知方位角个数与基本信息不同！" << endl;
		return false;
	}
	if (InfixDisN != fixDisNum)
	{
		cout << "平面网平差数据输入错误：文件输入已知边长个数与基本信息不同！" << endl;
		return false;
	}
	return dateflag = true;
}

/* 逐测站进行近似方位角推算 */
void PlaneNet::calStationsA0()
{
	int n = obsNum + fixAlpNum + fixDisNum;                   // 利用所有输入数据
	for (int i = 0; i < stationsNum; i++)                     // 逐测站计算
	{
		st[i].calA0();                                        // 测站坐标方位角推算                  
		for (int k = 0; k < n; k++)
			if (L[k].A0 != UNK)								  // 若某观测值近似坐标方位角已知
				for (int k1 = 0; k1 < n; k1++)                // 已知近似坐标方位角向网内传播
				{
					if (L[k1].A0 != UNK)
						continue;                             // 若搜索观测值近似方位角已知
					if (L[k1].startp == L[k].endp && L[k1].endp == L[k].startp)
					{										  // 向起、终点相反的同边观测值传递近似方位角
						if (L[k].A0 - PI >= 0)
							L[k1].A0 = L[k].A0 - PI;
						else
							L[k1].A0 = L[k].A0 + PI;
					}
					if (L[k1].startp == L[k].startp && L[k1].endp == L[k].endp)
						L[k1].A0 = L[k].A0;					  // 向起、终点相同的同边观测值传递近似方位角
				}
	}
}

/* 两观测值共边的判断 */
bool PlaneNet::isSameSide(PlaneNetObser& a, PlaneNetObser& b)
{
	if (a.startp == b.startp && a.endp == b.endp || a.startp == b.endp && a.endp == b.startp)
		return true;                                          // 两观测值对应相同的两点，则同边
	else
		return false;                                         // 否则，不同边                                      
}

/* 方向观测值精度估算 */
Angle  PlaneNet::mo()                                         // 方向观测值精度估算
{
	int n(0), tt;                                             // n为可以计算角度闭合差的三角形个数；
	// tt为三角形中的方向观测值个数,=6可计算闭合差
	double ss(0);						                      // 三角形角度闭合差的平方和
	Angle c1, c2, c3, c4, c5, c6;                             // 三角形的6个方向观测值
	Angle d1, d2, d3, s;                                      // 三角形的三个内角与闭合差s
	for (int i = 0; i < allPointsNum - 2; i++)
		for (int j = i + 1; j < allPointsNum - 1; j++)
			for (int k = j + 1; k < allPointsNum; k++)		  // 在网中搜索不同的三个点的组合
			{
				tt = 0;                                       // 统计在3个点间是否有6个方向观测值
				for (int l = 0; l < obsNum; l++)		  	  // 在观测值中搜索三点间的所有方向观测值
				{
					if (L[l].startp->i == i && L[l].endp->i == j && L[l].style == 1)
					{   // 起点是i点，终点是j点，且是方向观测值
						c1 = L[l].angle;					  // 方向观测值赋值给c1
						tt++;								  // 统计方向观测值个数
					}
					if (L[l].startp->i == i && L[l].endp->i == k && L[l].style == 1)
					{    // 起点是i点，终点是k点，且是方向观测值
						c2 = L[l].angle;					  // 方向观测值赋值给c2
						tt++;								  // 统计方向观测值个数
					}
					if (L[l].startp->i == j && L[l].endp->i == i && L[l].style == 1)
					{    // 起点是j点，终点是i点，且是方向观测值
						c3 = L[l].angle;					  // 方向观测值赋值给c3
						tt++;								  // 统计方向观测值个数
					}
					if (L[l].startp->i == j && L[l].endp->i == k && L[l].style == 1)
					{     // 起点是j点，终点是k点，且是方向观测值
						c4 = L[l].angle;					  // 方向观测值赋值给c4
						tt++;								  // 统计方向观测值个数
					}
					if (L[l].startp->i == k && L[l].endp->i == i && L[l].style == 1)
					{    // 起点是k点，终点是i点，且是方向观测值
						c5 = L[l].angle;                      // 方向观测值赋值给c5
						tt++;                                 // 统计方向观测值个数
					}
					if (L[l].startp->i == k && L[l].endp->i == j && L[l].style == 1)
					{    // 起点是k点，终点是j点，且是方向观测值
						c6 = L[l].angle;                      // 方向观测值赋值给c6
						tt++;                                 // 统计方向观测值个数
					}
				}
				if (tt < 6)
					continue;			                      // 若方向观测值少于6个，不能计算
				d1 = c2 - c1;					              // 计算三角形的内角d1
				if (d1 < 0)
					d1 = -d1;			                      // 对计算出负值的处理
				if (d1 > PI)
					d1 = 2 * PI - d1;	                      // 对计算出外角的处理
				d2 = c4 - c3;					              // 计算三角形的内角d2
				if (d2 < 0)
					d2 = -d2;
				if (d2 > PI)
					d2 = 2 * PI - d2;
				d3 = c6 - c5;					              // 计算三角形的内角d3
				if (d3 < 0)
					d3 = -d3;
				if (d3 > PI)
					d3 = 2 * PI - d3;
				s = d1 + d2 + d3 - PI;                        // 计算角度闭合差  	 
				ss += s * s;                                  // 计算角度闭合差平方和
				cout << " 三角形(" << Pt[i].name << "," << Pt[j].name << "," << Pt[k].name
					<< ")角度闭合差:   " << setFloat(s * RHO, 3) << "秒" << endl;
				if (fabs(s) > 2 * mAngle * sqrt(6.0))
					cout << "                  注意:此三角形可能含有观测粗差!!!" << endl;
				n++;							              // 已计算角度闭合差的三角形个数
			}
	if (n >= 2)									              // 若计算角度闭合差个数>=2
	{
		m0Estimate = sqrt(ss / 6.0 / (double)n);              // 计算方向观测中误差估计值	
		cout << "-----------------------------------------";
		cout << "----------------------------------" << endl;
		cout << "       方向观测精度估算值: +-" << m0Estimate * RHO << "秒" << endl;
		cout << "-----------------------------------------";
		cout << "----------------------------------" << endl;
		return m0Estimate;						              // 返回弧度制值
	}
	else
		return UNK;							                  // 不满足计算条件
}

/* 逆时针排列两边长计算近似坐标 */
PlaneNetPoint PlaneNet::backClock(PlaneNetPoint& A, PlaneNetPoint& B, double d1, double d2)
{    // A、B、C为逆时针排列的三个点，A、B为已知点，C为未知点，d1为BC边长，d2为AC边长
	PlaneNetPoint C;                            // 定义近似坐标未知点C
	double d0 = calDist(A, B);                  // 计算已知点间边长/近似边长
	if (d0 == UNK)
		return C;                               // 若不可计算，返回未知点 
	Angle aBA = calAlp(B, A);                   // 计算BA方向的近似坐标方位角
	if (aBA == UNK)
		return C;                               // 若不可计算，返回未知点
	Angle agB = acos((d0 * d0 + d1 * d1 - d2 * d2) / (2 * d0 * d1));
	// 余弦定理计算B点三角形内角
	PlaneNetObser BC;                           // 设计B到C间的观测值
	BC.startp = &B;                             // 起点为B
	BC.endp = &C;                               // 终点为C
	BC.dist0 = d1;                              // 对BC的近似边长赋值
	BC.A0 = aBA + agB;                          // 计算BC的近似方位角
	if (BC.A0 >= 2 * PI)
		BC.A0 = BC.A0 - 2 * PI;
	directCalXY0(BC);                           // 通过坐标正算计算C点近似坐标
	return C;                                   // 返回计算点C
}

/* 两边长交会近似坐标计算 */
bool PlaneNet::calXY0By2Dist(PlaneNetObser& a, PlaneNetObser& b)
{
	PlaneNetPoint* A, * B, * C;			// A、B为已知点，C为未知点(需要用户确定A、B、C的逆时针图形结构）
	// 1 排除不满足计算的条件
	if (a.style != 2 && a.style != 4 || b.style != 2 && b.style != 4)	//若观测值无边长数据
		return false;													//退出
	if (a.startp->X0 == UNK && a.endp->X0 == UNK ||						// a端点近似坐标均已知或未知
		a.startp->X0 != UNK && a.endp->X0 != UNK)
		return false;
	if (b.startp->X0 == UNK && b.endp->X0 == UNK ||						// b端点近似坐标均已知或未知
		b.startp->X0 != UNK && b.endp->X0 != UNK)
		return false;
	if (a.startp->X0 != UNK)											// 若a起点已知，终点未知
	{
		A = a.startp;                                   // A为观测值a起点（已知）                                                
		C = a.endp;                                     // C为观测值a终点（未知点）
	}
	else												// 若a终点已知，起点未知
	{
		A = a.endp;                                     // A为a终点
		C = a.startp;                                   // C为a起点
	}
	if (b.startp->X0 != UNK)
	{
		B = b.startp;                                   // B为b起点
		if (C != b.endp)                                // 若两边未知点不相同，不能计算
			return false;
	}
	else
	{
		B = b.endp;										// B为b终点
		if (C != b.startp)
			return false;                               // 两边未知点不相同，不能计算
	}
	if (A == B)
		return false;                                   // 若两已知点相同，不能计算
	// 2 近似坐标计算
	cout << " *******正在进行两边长交会近似坐标计算，请确定下面三角形的形状*******" << endl;
	cout << "       1. (" << A->name << "-->" << B->name << "-->" << C->name << ")" << endl;
	cout << "       2. (" << B->name << "-->" << A->name << "-->" << C->name << ")" << endl;
	cout << "   请选择三角形(" << A->name << "," << B->name << ","
		<< C->name << ")顶点逆时针排列的序号:";
	int xz;
	cin >> xz;											// 由用户确定ABC三点的逆时针排列关系
	PlaneNetPoint PP;
	if (xz == 1)
		PP = backClock(*A, *B, b.dist0, a.dist0);
	else if (xz == 2)
		PP = backClock(*B, *A, a.dist0, b.dist0);
	else
		return false;
	C->X0 = PP.X0;										// 计算未知点坐标
	C->Y0 = PP.Y0;
	return true;                                        // 计算成功
}

/* 两近似方位角交会近似坐标计算 */
bool PlaneNet::calXY0By2A0(PlaneNetObser& a1, PlaneNetObser& a2)    // 两近似方位角交会近似坐标计算
{
	if (isSameSide(a1, a2))
		return false;							                    // 若两观测值同边无法计算
	if (a1.A0 == UNK || a2.A0 == UNK)
		return false;					                            // 若无近似方位角无法计算
	if (a1.dist0 != UNK || a2.dist0 != UNK)
		return false;			                                    // 若有近似边长不进行计算
	PlaneNetPoint* a1_K, * a2_K, * WZ;                              // 定义已知点与未知点指针
	if (a1.startp->X0 != UNK && a1.endp->X0 == UNK)					// 若a1起点已知终点未知
	{
		WZ = a1.endp;												// 未知点为a1的终点
		a1_K = a1.startp;											// a1的起点近似坐标已知
	}
	else if (a1.startp->X0 == UNK && a1.endp->X0 != UNK)			// 若a1终点已知起点未知
	{
		WZ = a1.startp;												// 未知点为a1的起点
		a1_K = a1.endp;
	}
	else
		return false;												// a1不满足计算条件,退出 
	if (a2.startp->X0 != UNK && a2.endp->X0 == UNK && WZ == a2.endp)
		a2_K = a2.startp;	          	                            // a2起点已知，终点未知且与a1未知点相同                              
	else if (a2.startp->X0 == UNK && a2.endp->X0 != UNK && WZ == a2.startp)
		a2_K = a2.endp;			                             // a2终点已知，起点未知且与a1未知点相同    
	else
		return false;			                             // 否则，a2不满足计算条件
	double k1, k2;                                           // a1与a2边的斜率
	if (a1.A0 == PI / 2.0 || a1.A0 == 3 * PI / 2.0)
		k1 = 1;                                              // a1斜率为∞的处理
	else
		k1 = tan(a1.A0);                                     // 计算a1方向斜率
	if (a2.A0 == PI / 2.0 || a2.A0 == 3 * PI / 2.0)
		k2 = 1;                                              // a2斜率为∞的处理
	else
		k2 = tan(a2.A0);                                     // 计算a2方向斜率
	Mat A(2, 2), L(2, 1), X;                                 // 定义计算矩阵
	A(0, 0) = k1; A(0, 1) = -1;                              // 设置系数阵A第1行元素                          
	A(1, 0) = k2; A(1, 1) = -1;                              // 设置系数阵A第2行原始
	L(0, 0) = k1 * a1_K->X0 - a1_K->Y0;                      // 设置常数项第一个元素
	L(1, 0) = k2 * a2_K->X0 - a2_K->Y0;                      // 设置常数项第二个元素
	if (k1 == 1)                                             // a1斜率为∞的处理                                  
	{
		L(0, 0) = a1_K->X0;
		A(0, 1) = 0;
	}
	if (k2 == 1)                                             // a1斜率为∞的处理
	{
		L(1, 0) = a2_K->X0;
		A(1, 1) = 0;
	}
	if (A.rank() != 2)
		return false;                                        // 若矩阵A不满秩，退出
	X = A.inverse() * L;                                     // 计算未知数
	WZ->X0 = X.getElem(0, 0);								 // 对未知点X0赋值      
	WZ->Y0 = X.getElem(1, 0);                                // 对未指点Y0赋值
	return true;											 // 计算成功，退出
}

/* 三边长交会法计算近似坐标 */
bool PlaneNet::calXY0By3Dist(PlaneNetObser& a, PlaneNetObser& b, PlaneNetObser& c)
{
	if (isSameSide(a, b) || isSameSide(b, c) || isSameSide(a, c))
		return false;										 // 若三观测值有同边条件，不能计算
	if (a.dist0 == UNK || b.dist0 == UNK || c.dist0 == UNK)	 // 若有观测值无近似边长
		return false;										 // 不进行计算      
	PlaneNetPoint* F1, * F2, * F3, * NK;					 // 定义已知点与未知点指针NK
	if (a.startp->X0 != UNK && a.endp->X0 == UNK)			 // a起点已知,终点未知
	{
		F1 = a.startp;									     // F1指向a的起点
		NK = a.endp;									     // NK指向a的终点
	}
	else if (a.startp->X0 == UNK && a.endp->X0 != UNK)       // a终点已知,起点未知
	{
		F1 = a.endp;									     // F1指向a的终点
		NK = a.startp;									     // NK指向a的起点
	}
	else
		return false;									     // a不满足计算条件，退出
	if (b.startp->X0 != UNK && b.endp->X0 == UNK && NK == b.endp)
		F2 = b.startp;                                       // b起点已知，终点未知且与NK相同
	else if (b.startp->X0 == UNK && b.endp->X0 != UNK && NK == b.startp)
		F2 = b.endp;                                         // b终点已知，起点未知且与NK相同
	else
		return false;									     // b不满足计算条件，退出            
	if (c.startp->X0 != UNK && c.endp->X0 == UNK && NK == c.endp)
		F3 = c.startp;                                       // c起点已知，终点未知且与NK相同
	else if (c.startp->X0 == UNK && c.endp->X0 != UNK && NK == c.startp)
		F3 = c.endp;                                         // c终点已知，起点未知且与NK相同
	else
		return false;									     // c不满足计算条件，失败退出
	if (F3 == F1 || F3 == F2 || F1 == F2)
		return false;                                        // 若存在已知点相同则不能计算，退出函数
	Mat A(2, 2), L(2, 1), X(2, 1);                           // 三边长条件求差形成计算模型
	A(0, 0) = F1->X0 - F2->X0;  A(0, 1) = F1->Y0 - F2->Y0;   // 计算矩阵A与常数项L元素 
	A(1, 0) = F1->X0 - F3->X0;  A(1, 1) = F1->Y0 - F3->Y0;
	L(0, 0) = (-a.dist0 * a.dist0 + b.dist0 * b.dist0 + F1->X0 * F1->X0
		- F2->X0 * F2->X0 + F1->Y0 * F1->Y0 - F2->Y0 * F2->Y0) / 2.0;
	L(1, 0) = (-a.dist0 * a.dist0 + c.dist0 * c.dist0 + F1->X0 * F1->X0
		- F3->X0 * F3->X0 + F1->Y0 * F1->Y0 - F3->Y0 * F3->Y0) / 2.0;
	if (A.rank() != 2)
		return false;                                        // 若系数阵A不满秩,失败退出
	X = A.inverse() * L;								     // 计算未知数
	NK->X0 = X(0, 0);									     // 未知点赋值
	NK->Y0 = X(1, 0);
	return true;										     // 计算成功，退出                             
}

/* 坐标正算法近似坐标计算 */
bool PlaneNet::directCalXY0(PlaneNetObser& a)
{
	if (a.startp->X0 != UNK && a.endp->X0 == UNK && a.A0 != UNK && a.dist0 != UNK)
	{   // 起点已知、终点未知，且有近似方位角和近似边长
		a.endp->X0 = a.startp->X0 + cos(a.A0) * a.dist0;     // 起点坐标+坐标增量   
		a.endp->Y0 = a.startp->Y0 + sin(a.A0) * a.dist0;
		return true;                                         // 计算成功
	}
	else if (a.startp->X0 == UNK && a.endp->X0 != UNK && a.A0 != UNK && a.dist0 != UNK)                                                       // 终点已知，起点未知
	{   // 终点已知、起点未知，且有近似方位角和近似边长
		a.startp->X0 = a.endp->X0 - cos(a.A0) * a.dist0;     // 终点坐标-坐标增量
		a.startp->Y0 = a.endp->Y0 - sin(a.A0) * a.dist0;
		return true;                                         // 计算成功，退出
	}
	else
		return false;                                        // 计算失败，退出
}

/* 角度后方交会法计算近似坐标 */
bool PlaneNet::calXY0ByResection(PlaneNetObser& a, PlaneNetObser& b, PlaneNetObser& c)
{
	//1 排除不能用后方交会计算的情况(利用同一测站的三个方向观测值进行计算)
	if (a.style != 1 || b.style != 1 || c.style != 1)
		return false;                                                   // 若有非方向观测值
	if (a.startp != b.startp || a.startp != c.startp
		|| b.startp != c.startp || a.startp->X0 != UNK)
		return false;	                                                // 起点不同或已知
	if (a.endp == b.endp || a.endp == c.endp || b.endp == c.endp        // 若有终点相同
		|| a.endp->X0 == UNK || b.endp->X0 == UNK || c.endp->X0 == UNK) // 或终点未知
		return false;													// 不进行计算
	if (a.A0 != UNK || b.A0 != UNK || c.A0 != UNK)
		return false;                                                   // 若有近似坐标方位角
	//2 对三个方向观测值a、b、c按数值大小进行排序(角度值由小到大)   
	PlaneNetObser LL[3];                                                // 定义观测值数组
	LL[0] = a;
	LL[1] = b;
	LL[2] = c;                                                          // 观测值数组赋值                                  
	for (int i = 0; i < 2; i++)
		for (int j = i + 1; j < 3; j++)
			if (LL[i].angle > LL[j].angle)								// 对方向观测值由小到大进行排序
			{
				PlaneNetObser LL3;
				LL3 = LL[i];
				LL[i] = LL[j];
				LL[j] = LL3;
			}
	//3 计算三个已知点对应的三角形ABC的内角
	Angle A, B, C, af, bt, B1, B2;
	B = calAlp(*(LL[1].endp), *(LL[0].endp)) - calAlp(*(LL[1].endp), *(LL[2].endp));  //  B内角
	A = calAlp(*(LL[0].endp), *(LL[2].endp)) - calAlp(*(LL[0].endp), *(LL[1].endp));  //  A内角
	C = calAlp(*(LL[2].endp), *(LL[1].endp)) - calAlp(*(LL[2].endp), *(LL[0].endp));  //  C内角
	B = fabs(B);
	if (B > PI)
		B = 2 * PI - B;                                                 // 若算出外角
	A = fabs(A);
	if (A > PI)
		A = 2 * PI - A;                                                 // 若算出外角
	C = fabs(C);
	if (C > PI)
		C = 2 * PI - C;                                                 // 若算出外角
	//4 计算三个方向观测值形成的两个角度	
	af = LL[1].angle - LL[0].angle;                                     // B与A间夹角
	bt = LL[2].angle - LL[1].angle;                                     // C与B间夹角
	//5 计算角B被第二个观测值分成的两个角度，从未知点处看，在观测值左侧为B1，右侧为B2 
	B1 = atan((1 / tan(A) - 1 / tan(bt)) / (1 - 1 / tan(A) / tan(af) - 1 / tan(B) * (1 / tan(af) + 1 / tan(bt))));
	if (B1 < 0)
		B1 = B1 + PI;
	B2 = atan((1 / tan(C) - 1 / tan(af)) / (1 - 1 / tan(C) / tan(bt) - 1 / tan(B) * (1 / tan(af) + 1 / tan(bt))));
	if (B2 < 0)
		B2 = B2 + PI;
	//6 推算LL[1]与LL[0]的近似方位角
	LL[1].A0 = calAlp(*(LL[1].endp), *(LL[0].endp)) - B1 + PI;          // 计算LL[1]的近似坐标方位角
	LL[0].A0 = LL[1].A0 - af;                                           // 计算LL[0]的近似坐标方位角  
	//7 使用两近似方位角交会计算近似坐标  
	return calXY0By2A0(LL[0], LL[1]);
}

/* 两边一角交会计算近似坐标
   用两个方向观测值的夹角判断两边长交会的三角形逆时针排列结构
*/
bool PlaneNet::calXY0By2AngDist0(PlaneNetObser& a1, PlaneNetObser& a2)
{
	if (isSameSide(a1, a2))
		return false;							                        // 观测值同边不能计算
	if (a1.A0 != UNK || a2.A0 != UNK || a1.startp->X0 != UNK)           // 若有近似方位角不计算
		return false;												    // 若坐标已知，不用计算           
	if (a1.style != 1 || a2.style != 1)
		return false;				                                    // 需用方向观测值计算夹角
	if (a1.startp != a2.startp || a1.dist0 == UNK || a2.dist0 == UNK)   // 起点不同不能计算
		return false;												    // 无近似边长不能计算
	if (a1.endp->X0 == UNK || a2.endp->X0 == UNK)
		return false;		                                            // 终点未知不能计算
	double JJ = a2.angle - a1.angle;								    // 计算两个方向间的夹角
	PlaneNetPoint RE;												    // 声明未知点
	if (JJ > 0 && JJ < PI || JJ < -PI)								    // 测站看:a2在右，a1在左
		RE = backClock(*a2.endp, *a1.endp, a1.dist0, a2.dist0);		    // 计算RE的近似坐标
	if (JJ > PI || JJ<0 && JJ>-PI)									    // 测站看:a1在右，a2在左
		RE = backClock(*a1.endp, *a2.endp, a2.dist0, a1.dist0);		    // 计算RE的近似坐标
	a1.startp->X0 = RE.X0;											    // 未知点近似坐标赋值
	a1.startp->Y0 = RE.Y0;											    // 未知点近似坐标赋值
	return true;													    // 计算成功
}
/*用余弦定理计算近似边长*/
bool  PlaneNet::calDist0ByCos(PlaneNetObser& a1, PlaneNetObser& a2)
{
	//1 计算条件判断
	if (a1.style != 1 || a2.style != 1 || a1.startp != a2.startp)         // 非同一测站方向观测不计算
		return false;
	if (a1.dist0 == UNK || a2.dist0 == UNK)
		return false;                                                   // 无近似距离不能计算
	//2 找对边观测值（存储计算近似边长）
	int DB_K = -1;                                                        // 对边观测值号
	for (int i = 0; i < obsNum + fixAlpNum + fixDisNum; i++)
	{
		if (L[i].startp == a1.endp && L[i].endp == a2.endp ||
			L[i].startp == a2.endp && L[i].endp == a1.endp)
		{
			DB_K = i;
			break;
		}
	}
	if (DB_K == -1)                                                     // 对边无观测值或固定数据
		return false;
	if (L[DB_K].dist0 != UNK)
		return false;                                                   // 对边已有近似距离，不计算
	// 3 计算近似边长
	double b = a1.dist0, c = a2.dist0;
	Angle A = a2.angle - a1.angle;
	L[DB_K].dist0 = sqrt(b * b + c * c - 2 * b * c * cos(A));
	return true;
}

/* 无定向导线计算平面网未知点的近似坐标
   计算已知点不相邻的控制网近似坐标
*/
bool PlaneNet::calXY0ByNoDirSides()
{
	if (fixPointsNum < 2 || angleNum == 0)              // 若已知点数＜2或无方向观测值 
		return false;                                   // 退出
	int N = obsNum + fixDisNum + fixAlpNum;             // 使用所有输入数据进行计算
	int obi;											// obi为选取的与第1个控制点相关的观测值序号
	bool flag = false;									// 是否继续迭代计算                     
	int Ob_fix_start = 0;								// 连接第一个控制点的观测值数
	for (int i = 0; i < N; i++)                         // 排除不需要用无定向导线的条件
	{
		if (L[i].startp->fixed == true && L[i].endp->fixed == true)
			return false;								// 只针对控制点不相邻的控制网       
		if (directCalXY0(L[i]))
			return false;	                            // 可用测量正算的不用本方法
		if (L[i].startp->i == 0 || L[i].endp->i == 0)
			Ob_fix_start++;								// 与第一已知点有关的观测值数
	}
	if (Ob_fix_start == 0)
		return false;                                   // 若无观测值与第一个已知点相连，计算失败
	//1. 将第二个控制点的近似坐标设置为未知(通过假设数据重新进行计算)    
	Pt[1].X0 = Pt[1].Y0 = UNK;
	//2. 确定一条起始边对应的观测值号（与第一个已知控制点相连接的任一方向观测值）
	for (int i = 0; i < N; i++)
		if (L[i].startp->i == 0 || L[i].endp->i == 0)
		{   // 若能找到具有近似方位角或近似边长的观测值则最好
			obi = i;
			if (L[i].A0 != UNK || L[i].dist0 != UNK)
				break;
		}
	//3. 假设起始边方位角与边长	 
	if (L[obi].A0 == UNK)
		L[obi].A0 = 0;				                    // 设定起始边近似方位角
	if (L[obi].dist0 == UNK)
		L[obi].dist0 = 1;			                    // 设定起始边近似边长                                     
	//4. 假设方位角的方向观测值测站推算	
	for (int i = 0; i < stationsNum; i++)
		calStationsA0();
	//5. 假设近似坐标计算 	
	PlaneNetPoint end;                                  // 无定向导线计算的终点(2号已知点)
	int NN = 0;											// 统计迭代计算次数
	do {
		NN++;											// 迭代计算次数
		flag = false;
		for (int i = 0; i < N; i++)
			directCalXY0(L[i]);							// 导线用坐标正算计算                               
		for (int i = 0; i < N - 1; i++)
			for (int j = i + 1; j < N; j++)
				calXY0By2A0(L[i], L[j]);                // 三角网用方位角交会计算
		if (Pt[1].X0 == UNK)
			flag = true;				                // 2号已知点近似坐标未算出                      
		if (NN > N)										// 多次迭代，仍不能计算近似坐标  
		{
			for (int j = 0; j < N; j++)                 // 观测值近似值复原
			{
				L[j].dist0 = L[j].A0 = UNK;
				if (L[j].style == 2 || L[j].style == 4)
					L[j].dist0 = L[j].dist;
				if (L[j].style == 3)
					L[j].A0 = L[j].A;
			}
			for (int j = 0; j < allPointsNum; j++)
			{
				if (j < fixPointsNum)
				{
					Pt[j].X0 = Pt[j].X;					// 近似坐标数据复原
					Pt[j].Y0 = Pt[j].Y;
				}
				else
					Pt[j].X0 = Pt[j].Y0 = UNK;
			}
			return false;								// 无定向导线计算失败
		}
	} while (flag);
	end.X0 = Pt[1].X0;
	end.Y0 = Pt[1].Y0;                                  // 用假设数据计算的第二个已知点近似坐标
	end.X = end.Y = UNK;
	//6. 计算改正后起始边坐标方位角与长度        
	L[obi].dist0 *= calDist(Pt[0], Pt[1]) / calDist(Pt[0], end);  // 起始边边长改正
	Angle ddf = calAlp(Pt[0], Pt[1]) - calAlp(Pt[0], end);
	if (ddf < 0)
		ddf = ddf + 2 * PI;
	L[obi].A0 = ddf;                                    // 各观测值方位角改正
	//7. 各点近似坐标复原为输入状态        
	for (int i = 0; i < allPointsNum; i++)
		if (i < fixPointsNum)
		{
			Pt[i].X0 = Pt[i].X;
			Pt[i].Y0 = Pt[i].Y;
		}
		else
			Pt[i].X0 = Pt[i].Y0 = UNK;
	//8. 观测值近似方位角改正        
	for (int i = 0; i < N; i++)
		if (i != obi && L[i].A0 != UNK)
			L[i].A0 = ddf + L[i].A0;
	//9. 计算改正后各点的近似坐标 
	NN = 0;
	do
	{
		flag = false;
		NN++;
		for (int i = 0; i < N; i++)
			directCalXY0(L[i]);                         // 导线用坐标正算方法     
		for (int i = 0; i < N - 1; i++)
			for (int j = i + 1; j < N; j++)
				calXY0By2A0(L[i], L[j]);                // 三角网用方位角交会  
		for (int i = fixPointsNum; i < allPointsNum; i++)
			if (Pt[i].X0 == UNK)
				flag = true;
		if (NN > obsNum)
			return false;                               // 不能计算所有点近似坐标
	} while (flag);
	return true;
}

/* 计算控制网未知点的近似坐标 */
bool PlaneNet::setX0Y0()
{
	int t, time;                                        // t存在近似坐标未知的标志
	t = time = 0;                                       // time为近似坐标计算的迭代次数
	int n = obsNum + fixDisNum + fixAlpNum;             // 由观测值与固定数据构成的观测值总数
	do
	{
		time++;
		cout << "近似坐标计算次数： " << time << endl;
		if (time > 3 * n)						        // 若经3n次循环，则说明不能计算近似坐标
		{
			cout << "   平面网近似坐标计算错误:输入数据不满足近似坐标计算条件！" << endl;
			cout << "   以下未知点近似坐标不能计算:" << endl;
			for (int i = fixPointsNum; i < allPointsNum; i++)
				if (Pt[i].X0 == UNK || Pt[i].Y0 == UNK)
					cout << "   " << Pt[i].name;
			cout << endl;
			return false;                               // 未知点近似坐标计算失败,退出函数
		}
		// 1.由已知近似坐标、近似边长推算观测值的近似方位角与边长
		for (int i = 0; i < n; i++)
		{
			//1.1 由近似坐标计算观测边的近似方位角与近似边长
			L[i].calA0dist0();
			//1.2 已知近似边长的网内传播 
			for (int k = 0; k < n; k++)
			{
				if (L[i].dist0 != UNK && isSameSide(L[k], L[i]) && L[k].dist0 == UNK)
					L[k].dist0 = L[i].dist0;
				//1.3 已知近似方位角的网内传播
				if (L[i].A0 != UNK && L[k].A0 == UNK && L[k].startp == L[i].endp
					&& L[k].endp == L[i].startp)
				{                                       // 向起、终点相反的观测值传递近似方位角
					if (L[i].A0 - PI >= 0)
						L[k].A0 = L[i].A0 - PI;
					else
						L[k].A0 = L[i].A0 + PI;
				}
				if (L[i].A0 != UNK && L[k].A0 == UNK && L[k].startp == L[i].startp
					&& L[k].endp == L[i].endp)
					L[k].A0 = L[i].A0;                  // 向起、终点相同的观测值传递近似方位角
			}
		}
		// 2. 逐测站推算观测值的近似方位角
		calStationsA0();
		// 3.近似坐标计算
		for (int i = 0; i < n; i++)                     // 使用一个观测值的计算函数
			directCalXY0(L[i]);					        // 3.1 坐标正算
		for (int i = 0; i < n - 1; i++)
			for (int j = i + 1; j < n; j++)             // 使用两个观测值的计算函数
			{
				calXY0By2A0(L[i], L[j]);                // 3.2 两方位角交会
				calXY0By2AngDist0(L[i], L[j]);	        // 3.3 边角后方交会
				if (time > 2 * n)                       // 2n次循环后使用两边长交会方法
					calXY0By2Dist(L[i], L[j]);          // 3.4 两边长交会 
				calDist0ByCos(L[i], L[j]);              // 3.5 利用余弦定理计算对边边长
			}
		for (int i = 0; i < obsNum - 2; i++)
			for (int j = i + 1; j < obsNum - 1; j++)
				for (int k = j + 1; k < obsNum; k++)	// 使用三个观测值的计算函数
				{
					calXY0ByResection(L[i], L[j], L[k]);// 3.5 角度后方交会
					calXY0By3Dist(L[i], L[j], L[k]);	// 3.6 三边长交会	  
				}
		if (time > n)
			calXY0ByNoDirSides();			            // 3.7 n次后开始用无定向导线函数
		// 4. 迭代条件的判断        
		t = 0;
		for (int i = fixPointsNum; i < allPointsNum; i++)
			if (Pt[i].X0 == UNK)
				t = 1;			                        // 仍有近似坐标未知情况
	} while (t == 1);								    // 若有近似坐标未知，继续计算
	// 5 近似坐标屏幕输出
	cout.precision(11);
	cout << "---------------------------------------------------------------" << endl;
	cout << endl << "    未知点近似坐标:           " << endl;
	cout << "---------------------------------------------------------------" << endl;
	for (int ii = fixPointsNum; ii < allPointsNum; ii++)
		cout << "         " << Pt[ii].name << "  " << setFloat(Pt[ii].X0, 3)
		<< "  " << setFloat(Pt[ii].Y0, 3) << endl;
	cout << "---------------------------------------------------------------" << endl;
	return true;									    // 计算成功
}

/* 设置平面网平差的A,P,L矩阵 */
void PlaneNet::setAdj()
{
	// 1 确定平差模型aa的数据
	adjObject.m = obsNum;                                               // 观测值个数(不含固定数据)
	adjObject.n = 2 * (allPointsNum - fixPointsNum) + angStationsNum;   // 未知数个数（只包含未知点坐标+定向角）
	adjObject.s = fixAlpNum + fixDisNum;                                // 限制条件数(只保留固定数据，去掉已知点限制条件)
	adjObject.setMatsRowsCols(adjObject.m, adjObject.n, adjObject.s);   // 设置平差对象adjObject矩阵的阶数  
	// 2 确定观测值的权阵P
	if (!angleNum)                                       // 若无方向观测值
		m0 = mSA + mSB / 1000;                   // 以1km的边长测量中误差做为单位权中误差
	else
		m0 = mAngle;                                     // 否则，以方向观测中误差作为单位权中误差
	for (int i = 0; i < adjObject.m; i++)
		adjObject.P(i, i) = m0 * m0 / L[i].mL / L[i].mL; // 计算每个观测值的权
	// 3 误差方程系数阵A与固定数据的限制条件矩阵C
	int Cn = 0;  // 限制条件编号从0开始
	for (int i = 0; i < obsNum + fixAlpNum + fixDisNum; i++)    // 误差方程与限制条件同时计算
	{
		L[i].calA0dist0();                                // 用近似坐标计算近似坐标方位角和近似边长
		double s = L[i].dist0;                            // 计算观测值近似边长
		double ss = s * s;                                // 边长平方
		double dy = L[i].endp->Y0 - L[i].startp->Y0;      // 坐标增量dy
		double dx = L[i].endp->X0 - L[i].startp->X0;      // 坐标增量dx
		double aki = dy / ss;                             // 计算系数a
		double bki = -1 * dx / ss;                        // 计算系数b
		if (L[i].style == 1)                              // 方向观测值误差方程系数 
		{
			// 测站定向角未知数系数（定向角未知数排在坐标未知数之后）
			adjObject.A(i, 2 * (allPointsNum - fixPointsNum) + L[i].Ang_sti) = -1;
			if (!L[i].startp->fixed)
				adjObject.A(i, 2 * (L[i].startp->i - fixPointsNum)) = aki;
			if (!L[i].startp->fixed)
				adjObject.A(i, 2 * (L[i].startp->i - fixPointsNum) + 1) = bki;
			if (!L[i].endp->fixed)
				adjObject.A(i, 2 * (L[i].endp->i - fixPointsNum)) = -aki;
			if (!L[i].endp->fixed)
				adjObject.A(i, 2 * (L[i].endp->i - fixPointsNum) + 1) = -bki;
		}
		if (L[i].style == 2)											// 边长观测值误差方程系数
		{
			if (!L[i].startp->fixed)
				adjObject.A(i, 2 * (L[i].startp->i - fixPointsNum)) = bki * s;
			if (!L[i].startp->fixed)
				adjObject.A(i, 2 * (L[i].startp->i - fixPointsNum) + 1) = -aki * s;
			if (!L[i].endp->fixed)
				adjObject.A(i, 2 * (L[i].endp->i - fixPointsNum)) = -bki * s;
			if (!L[i].endp->fixed)
				adjObject.A(i, 2 * (L[i].endp->i - fixPointsNum) + 1) = aki * s;
		}
		if (L[i].style == 4)											// 固定边长限制条件系数
		{
			if (!L[i].startp->fixed)
				adjObject.C(Cn, 2 * (L[i].startp->i - fixPointsNum)) = bki * s;
			if (!L[i].startp->fixed)
				adjObject.C(Cn, 2 * (L[i].startp->i - fixPointsNum) + 1) = -aki * s;
			if (!L[i].endp->fixed)
				adjObject.C(Cn, 2 * (L[i].endp->i - fixPointsNum)) = -bki * s;
			if (!L[i].endp->fixed)
				adjObject.C(Cn, 2 * (L[i].endp->i - fixPointsNum) + 1) = aki * s;
		}
		if (L[i].style == 3)											// 固定方位角限制条件系数 
		{
			if (!L[i].startp->fixed)
				adjObject.C(Cn, 2 * (L[i].startp->i - fixPointsNum)) = aki;
			if (!L[i].startp->fixed)
				adjObject.C(Cn, 2 * (L[i].startp->i - fixPointsNum) + 1) = bki;
			if (!L[i].endp->fixed)
				adjObject.C(Cn, 2 * (L[i].endp->i - fixPointsNum)) = -aki;
			if (!L[i].endp->fixed)
				adjObject.C(Cn, 2 * (L[i].endp->i - fixPointsNum) + 1) = -bki;
		}

		if (L[i].style == 3 || L[i].style == 4)
			Cn++;					                                    // 增加一个限制条件
	}
	// 4 边长观测值常数项L与固定数据限制条件的常数项W
	int Wn = 0;											// 限制条件常数项编号
	for (int i = 0; i < obsNum + fixAlpNum + fixDisNum; i++)
	{
		if (L[i].style == 3)											// 固定方位角限制条件常数项   
			adjObject.W(Wn, 0) = L[i].A - L[i].A0;						// 常数项等于观测值-近似值
		if (L[i].style == 2)											// 边长观测值误差方程常数项
			adjObject.l(i, 0) = L[i].dist - L[i].dist0;					// 常数项等于观测值-近似值
		if (L[i].style == 4)											// 固定边长限制条件常数项
			adjObject.W(Wn, 0) = L[i].dist - L[i].dist0;				// 常数项等于观测值-近似值
		if (L[i].style == 4 || L[i].style == 3)
			Wn++;					                                    // 增加一个限制条件数
	}
	// 5 方向观测值误差方程常数项计算
	for (int j = 0; j < stationsNum; j++)								// 在所有测站间循环
	{
		if (st[j].aglNum == 0)
			continue;								                    // 若本测站无方向观测值则转到下一测站
		int n = -1;															// 测站起始方向对应的观测值号
		for (int h = 0; h < obsNum; h++)
			if (L[h].sti == j && L[h].style == 1)						// 寻找本测站第一个方向观测值
			{
				n = h;													// 找到测站起始方向的观测值号
				break;
			}
		for (int i = n; i < obsNum; i++)
			if (L[i].style == 1 && L[i].sti == j)						// 寻找本测站方向观测值
			{
				Angle Ang = L[i].A0 - L[n].A0;							// 由近似方位角计算夹角
				if (Ang < 0)
					Ang = Ang + 2 * PI;
				Angle JD = L[i].angle - L[n].angle;						// 由观测值计算夹角
				if (JD < 0)
					JD = JD + 2 * PI;
				adjObject.l(i, 0) = JD - Ang;							// 观测夹角-近似方位角计算夹角 
			}
	}
}

/* 抗差估计开关 */
void PlaneNet::setRobust(bool TF, double m1_m0)
{
	adjObject.setRobust(TF);
	if (TF)
		adjObject.setIteCdt(m1_m0);
}

/* 控制网单次平差计算 */
bool PlaneNet::doSingleAdj()
{
	if (!dateflag)
	{
		cout << "bool PlaneNet::doSingleAdj()错误：无输入数据！" << endl;
		return false;
	}
	cout.precision(5);
	// 1 平差计算
	if (!adjObject.doAdj())                                     // 若平差计算失败
	{
		cout << "平面网:" << netName << " 平差失败:法方程矩阵不可逆！" << endl;
		return false;
	}
	cout << "---------------------------------------------------------------------------" << endl;
	cout << endl << "    未知数改正数:           " << endl;
	cout << "---------------------------------------------------------------------------" << endl;
	for (int i = 0; i < adjObject.n; i++)
		cout << "       " << adjObject.X(i, 0) << endl;         // 输出未知点坐标改正数和定向角改正数
	cout << "---------------------------------------------------------------------------" << endl;
	cout << endl << "    观测值改正数:" << endl;
	cout << "---------------------------------------------------------------------------" << endl;
	for (int i = 0; i < obsNum; i++)							// 输出边长与方向观测值改正数                        
	{
		if (L[i].style == 1)
			cout << "      Vang = " << adjObject.V(i, 0) * RHO << "″" << endl;
		if (L[i].style == 2)
			cout << "      Vdis = " << adjObject.V(i, 0) << " m" << endl;
	}
	cout << "---------------------------------------------------------------------------" << endl;
	if (angleNum)   //若有方向观测，以角度为单位权中误差，否则以边长观测确定单位权中误差
		cout << endl << "   平差单位权中误差: +- " << adjObject.m0 * RHO << "″ " << endl;
	else
		cout << endl << "   平差单位权中误差: +- " << adjObject.m0 << " m/km" << endl;
	cout << "---------------------------------------------------------------------------" << endl;
	cout << endl << "   未知点坐标: " << endl;
	cout << "---------------------------------------------------------------------------" << endl;
	// 更新未知点坐标（未知参数按顺序排列：先所有未知点X坐标，再所有未知点Y坐标，最后定向角）
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		int idx = 2 * (i - fixPointsNum);                     // 未知点在未知参数数组中的索引
		Pt[i].X = Pt[i].X0 + adjObject.X(idx, 0);             // 计算未知数X
		Pt[i].Y = Pt[i].Y0 + adjObject.X(idx + 1, 0);         // 计算未知数Y
		Pt[i].X0 = Pt[i].X;                                   // 重置近似坐标X0，用于平差迭代计算 
		Pt[i].Y0 = Pt[i].Y;                                   // 重置近似坐标Y0，用于平差迭代计算                                     
		cout.precision(11);
		cout.width(12);
		cout << "    " << Pt[i].name << "  " << setFloat(Pt[i].X, 5) << "  " << setFloat(Pt[i].Y, 5) << endl;
	}
	cout << "---------------------------------------------------------------------------" << endl;
	cout << endl << "   未知点坐标协方差阵:" << endl;
	cout << "---------------------------------------------------------------------------" << endl;
	// 只输出未知点坐标对应的协方差阵部分（不包含定向角）
	int unknownCoordsNum = 2 * (allPointsNum - fixPointsNum);
	for (int i = 0; i < unknownCoordsNum; i++)
	{
		cout << "    ";
		cout.precision(5);
		for (int j = 0; j < unknownCoordsNum; j++)
			cout << adjObject.DXX(i, j) << " ";                 // 输出未知点坐标对应的协方差阵
		cout << endl;
	}
	cout << "---------------------------------------------------------------------------" << endl << endl;
	return true;                                                // 计算成功
}

//*************************为平面控制网重载<<***************************************
ostream& operator <<(ostream& ou, PlaneNet& A)
{
	if (!A.dateflag)
		return ou;                                              // 无数据，不输出
	ou.width(5); ou.right; ou.precision(11);
	// 1网的基本信息输出
	if (A.flag)
	{
		if (A.adjObject.getRobust())
			ou << endl << "            平面控制网"
			<< A.netName << "(抗差估计 :|m1-m0|/m1<=" << A.adjObject.getIteCdt() << ")平差计算结果         " << endl;
		else
			ou << endl << "                 平面控制网" << A.netName << " 最小二乘平差计算结果         " << endl;
	}
	ou << "-----------------------------------------------------------------------" << endl;
	ou << "                          控制网总体信息      " << endl;
	ou << "-----------------------------------------------------------------------" << endl;
	ou << " 网名:" << A.netName << " 总点数: " << A.allPointsNum << " 已知控制点数: "
		<< A.fixPointsNum << " 测站数: " << A.stationsNum << "  观测值数: " << A.obsNum << endl
		<< " 固定边长数: " << A.fixDisNum << "  固定方位角数: " << A.fixAlpNum;
	ou << endl << " 角度测量中误差: " << A.mAngle * RHO << "″  边长误差加常数: " << A.mSA
		<< "m   边长误差乘常数: " << A.mSB << "ppm" << endl << endl;
	ou << "-----------------------------------------------------------------------" << endl;
	ou << "         已知控制点名         X                   Y                  " << endl;
	ou << "-----------------------------------------------------------------------" << endl;
	for (int i = 0; i < A.fixPointsNum; i++)
	{
		ou << "          ";
		ou.width(5);
		ou << A.Pt[i].name;                                           // 输出已知点点名
		ou << "    ";
		ou.width(13);
		ou << A.Pt[i].X;                                              // 输出X坐标
		ou << "       ";
		ou.width(13);
		ou << A.Pt[i].Y << endl;                                      // 输出Y坐标
	}
	ou << endl;
	ou << "-----------------------------------------------------------------------" << endl;
	ou << "  测站名  方向观测数  边长观测数    照准点  观测类型        观测值 " << endl;
	ou << "-----------------------------------------------------------------------" << endl;

	for (int j = 0; j < A.stationsNum; j++)                           // 按测站输出观测值
	{
		ou.width(6);
		ou << A.st[j].stp->name;                                      // 测站点名
		ou.width(12);
		ou << A.st[j].aglNum;                                         // 本测站方向观测数 
		ou.width(12);
		ou << A.st[j].sideNum << endl;                                // 本测站边长观测数
		for (int i = 0; i < A.st[j].obsNum; i++)                      // 输出测站全部观测值
		{
			ou << "                            ";
			ou.width(12);
			ou << A.st[j].obsPt[i]->endp->name << "       ";          // 照准点名
			if (A.st[j].obsPt[i]->style == 1)
				ou << "方向" << "    " << A.st[j].obsPt[i]->angle << endl;       // 方向观测值
			if (A.st[j].obsPt[i]->style == 2)
				ou << "边长" << "     " << A.st[j].obsPt[i]->dist << endl;       // 边长观测值
		}
		ou << "                        " << endl;
	}
	if (A.fixAlpNum + A.fixDisNum > 0)
	{                                // 若存在固定数据
		ou << "-----------------------------------------------------------------------" << endl;
		ou << "                           固定方位角与边长数据      " << endl;
		ou << "-----------------------------------------------------------------------" << endl;
		ou << "              起点名    终点名     数据类型      数     据   " << endl;
		ou << "-----------------------------------------------------------------------" << endl;
		for (int i = A.obsNum; i < A.obsNum + A.fixDisNum + A.fixAlpNum; i++)
		{                                                             // 固定数据在观测值数组最后
			ou << "              ";
			ou.width(6);
			ou << A.L[i].startp->name << "    ";                      // 输出起点名
			ou.width(6);
			ou << A.L[i].endp->name;                                  // 输出终点名
			ou.width(12);
			if (A.L[i].style == 4)                                    // 若是固定边长
			{
				ou << "      固定边长     ";
				ou << A.L[i].dist << endl;
			}
			if (A.L[i].style == 3)                                    // 若是固定方位角
			{
				ou << "    固定方位角    ";
				ou << A.L[i].A << endl;
			}
		}
		ou << "-----------------------------------------------------------------------" << endl;
	}
	ou << endl;
	if (!A.flag)
		return ou;                                                    // 若未成功平差，不输出计算结果
	// 2输出网的近似坐标计算结果
	ou << "-----------------------------------------------------------------------" << endl;
	ou << "                      未知点近似坐标      " << endl;
	ou << "-----------------------------------------------------------------------" << endl;
	ou << "                 Name            X(m)              Y(m)" << endl;
	ou << "-----------------------------------------------------------------------" << endl;
	for (int i = A.fixPointsNum; i < A.allPointsNum; i++)             // 针对未知点
	{
		ou << "            ";
		ou.precision(10);                                             // 保留10有效数字
		ou.width(6);
		ou << A.Pt[i].name << "        ";                             // 输出未知点点名
		ou.width(10);
		ou << setFloat(A.Pt[i].X0, 3) << "        ";                  // 输出X近似坐标
		ou.width(10);
		ou << setFloat(A.Pt[i].Y0, 3) << endl;                        // 输出Y近似坐标
	}
	ou << "-----------------------------------------------------------------------" << endl;
	// 3输出观测值的平差结果
	ou << "--------------------------------------------------------------------------------" << endl;
	if (A.angleNum > 0)
	{                                                                 // 若有方向观测值
		ou << "                              方向观测值平差结果" << endl;
		ou << "--------------------------------------------------------------------------------" << endl;
		ou << "     FROM      TO  TYPE       VALUE        M(″)    V(″)     RESULT         Ri" << endl;
		ou << "--------------------------------------------------------------------------------" << endl;
		for (int i = 0; i < A.obsNum; i++)
			if (A.L[i].style == 1)                                    // 若是方向观测值
			{
				ou.width(9); ou << A.L[i].startp->name;               // 起点名
				ou.width(8); ou << A.L[i].endp->name;                 // 终点名
				ou.width(6); ou << " 方向";
				ou.width(6); ou << A.L[i].angle;                      // 输出方向观测值
				ou.width(8); ou << setFloat(sqrt(A.AQAT(i, i)) * RHO, 2);              // 输出方向观测值中误差
				ou.width(9); ou << setFloat(A.adjObject.V(i, 0) * RHO, 2) << "  ";     // 输出方向观测值改正数
				Angle ADD = A.L[i].angle + A.adjObject.V(i, 0);                        // 方向观测值改正值
				ADD.secDigitNum = 4;                                  // ADD的秒值输出四位数
				ou << ADD << endl;                                    // 输出方向观测值改正值
			}
		ou << "--------------------------------------------------------------------------------" << endl;
	}
	if (A.sideNum > 0)                                                // 若有边长观测值
	{
		ou << "--------------------------------------------------------------------------------" << endl;
		ou << "                             边长观测值平差结果" << endl;
		ou << "--------------------------------------------------------------------------------" << endl;
		ou << "     FROM      TO  TYPE        VALUE(m)    M(cm)    V(cm)   RESULT(m)    " << endl;
		ou << "--------------------------------------------------------------------------------" << endl;
		for (int i = 0; i < A.obsNum; i++)
			if (A.L[i].style == 2)                                    // 若是边长观测值
			{
				ou.width(9); ou << A.L[i].startp->name;               // 起点名
				ou.width(8); ou << A.L[i].endp->name;                 // 终点名
				ou.width(6); ou << "边长";
				ou.width(16); ou << A.L[i].dist;                                              // 输出边长观测值
				ou.width(8); ou << setFloat(sqrt(A.AQAT(i, i)) * 100, 2);                     // 输出边长观测值中误差(cm)
				ou.width(9); ou << setFloat(A.adjObject.V(i, 0) * 100, 2) << " ";             // 输出边长观测值改正数(cm)
				ou.width(11); ou << setFloat(A.L[i].dist + A.adjObject.V(i, 0), 4) << endl;   // 输出边长观测值改正值
			}
		ou << "--------------------------------------------------------------------------------" << endl;
	}
	// 4输出坐标计算结果与精度
	ou << "-----------------------------------------------------------------------------------------" << endl;
	ou << "                                  平差坐标及其精度" << endl;
	ou << "-----------------------------------------------------------------------------------------" << endl;
	ou << "   Name            X(m)             Y(m)   MX(cm)  MY(cm) MP(cm) E(cm)  F(cm)     T(dms)  " << endl;
	ou << "-----------------------------------------------------------------------------------------" << endl;
	for (int i = 0; i < A.fixPointsNum; i++)                          // 先输出已知点坐标
	{
		ou.right;
		ou.precision(11);                                             // 右对齐，保留11有效数字
		ou.width(8); ou << A.Pt[i].name;                              // 输出已知点点名
		ou.width(17); ou << setFloat(A.Pt[i].X, 4);                   // 输出X坐标（输出4位小数）
		ou.width(16); ou << setFloat(A.Pt[i].Y, 4) << endl;           // 输出Y坐标（输出4位小数）
	}
	double Mx(0), My(0), Mp(0);                                       // 输出X、Y坐标与点位平均中误差
	for (int i = A.fixPointsNum; i < A.allPointsNum; i++)             // 输出未知点数据
	{
		ou.right; ou.precision(11);                                   // 右对齐，保留11有效数字
		ou.width(8); ou << A.Pt[i].name;                              // 输出未知点点名
		ou.width(17); ou << setFloat(A.Pt[i].X, 4);                   // 输出X坐标（输出4位小数）
		ou.width(16); ou << setFloat(A.Pt[i].Y, 4);                   // 输出Y坐标（输出4位小数）
		ou.precision(4);
		ou.width(8); ou << setFloat(A.Pt[i].mX * 100, 4);             // 输出X坐标中误差（/cm）
		ou.width(7); ou << setFloat(A.Pt[i].mY * 100, 4);             // 输出Y坐标中误差（/cm）
		ou.width(7); ou << setFloat(A.Pt[i].mp * 100, 4);             // 输出点位中误差（/cm）
		ou.width(7); ou << setFloat(A.Pt[i].E * 100, 4);              // 输出误差椭圆长半轴（/cm）
		ou.width(7); ou << setFloat(A.Pt[i].F * 100, 4) << " ";       // 输出误差椭圆短半轴（/cm）
		ou.precision(9);
		ou.width(11); ou << A.Pt[i].T << endl;
		Mx += A.Pt[i].mX * 100 / (A.allPointsNum - A.fixPointsNum);   // 计算mX的平均值（/cm）
		My += A.Pt[i].mY * 100 / (A.allPointsNum - A.fixPointsNum);   // 计算mY的平均值（/cm）
		Mp += A.Pt[i].mp * 100 / (A.allPointsNum - A.fixPointsNum);   // 计算mP的平均值（/cm）
	}
	ou.precision(4);
	ou << "-----------------------------------------------------------------------------------------" << endl;
	ou << "                Mx均值:  "; ou.width(5); ou << Mx;         // 输出Mx（/cm）
	ou << "      My均值:  "; ou.width(5); ou << My;                   // 输出My（/cm）
	ou << "      Mp均值:  "; ou.width(5); ou << Mp << endl;           // 输出Mp（/cm）
	ou << "-----------------------------------------------------------------------------------------" << endl << endl;
	// 5最弱点及精度
	ou << "                                    最弱点及其精度" << endl;
	ou << "-----------------------------------------------------------------------------------------" << endl;
	ou << "   Name            X(m)             Y(m)   MX(cm)  MY(cm) MP(cm) E(cm)  F(cm)     T(dms) " << endl;
	ou << "-----------------------------------------------------------------------------------------" << endl;
	double a(0);                                                      // a为最大点位中误差
	int n = -1;
	for (int i = A.fixPointsNum; i < A.allPointsNum; i++)             // 在未知点中搜索
		if (a <= A.Pt[i].mp)                                          // 点位中误差比较
		{
			a = A.Pt[i].mp;                                           // 寻找最大点位中误差
			n = i;                                                    // 寻找最弱点点号
		}
	ou.right;
	ou.precision(11);                                                 // 以下输出最弱点信息
	ou.width(8); ou << A.Pt[n].name;
	ou.width(17); ou << setFloat(A.Pt[n].X, 4);
	ou.width(16); ou << setFloat(A.Pt[n].Y, 4);
	ou.precision(4);
	ou.width(8); ou << setFloat(A.Pt[n].mX * 100, 4);
	ou.width(7); ou << setFloat(A.Pt[n].mY * 100, 4);
	ou.width(7); ou << setFloat(A.Pt[n].mp * 100, 4);
	ou.width(7); ou << setFloat(A.Pt[n].E * 100, 4);
	ou.width(7); ou << setFloat(A.Pt[n].F * 100, 4) << " ";
	ou.precision(9);
	ou.width(10);
	ou << A.Pt[n].T << endl;                                           // 输出误差椭圆长半轴方位角  
	ou << "-----------------------------------------------------------------------------------------" << endl;
	// 6 网点间边长、方位角及其相对精度（每个未知点与其它点间的边的相对精度）
	ou << "                                 网点间边长、方位角及其相对精度" << endl;
	ou << "--------------------------------------------------------------------------------------------------" << endl;
	ou << "  FROM       TO       A(dms)   MA(dfm)     S(m)      MS(cm)    S/MS     E(cm)   F(cm)     T(dms) " << endl;
	ou << "--------------------------------------------------------------------------------------------------" << endl;
	for (int i = 0; i < A.LL_n; i++)
	{
		ou.width(6); ou << A.LL[i].st.name;                                       // 边起点点名 
		ou.width(9); ou << A.LL[i].ed.name;                                       // 边终点点名
		ou.width(13); ou << A.LL[i].A;                                            // 边坐标方位角
		ou.width(9); ou << A.LL[i].MA;                                            // 边坐标方位角中误差
		ou.width(13); ou << setFloat(A.LL[i].S, 4);                               // 边长
		ou.width(8); ou << setFloat(A.LL[i].MS * 100, 3);                         // 边长中误差
		ou.width(11);
		if (A.LL[i].S / A.LL[i].MS > 10E+9)
			ou << "无穷大";                                                        // 边长相对误差分母   
		else  ou << setFloat(A.LL[i].S / A.LL[i].MS, 0);
		ou.width(8); ou << setFloat(A.LL[i].E * 100, 3);                           // 边相对误差椭圆长半轴
		ou.width(8); ou << setFloat(A.LL[i].F * 100, 3);                           // 边相对误差椭圆短半轴
		ou.width(12); ou << A.LL[i].T << endl;                                     // 边相对误差椭圆长半轴方位角   
	}
	ou << "--------------------------------------------------------------------------------------------------" << endl;
	// 7输出最弱边信息
	ou << "                                           最弱边及其精度" << endl;
	ou << "--------------------------------------------------------------------------------------------------" << endl;
	ou << "  FROM       TO       A(dms)   MA(dms)     S(m)      MS(cm)    S/MS     E(cm)   F(cm)     T(dms) " << endl;
	ou << "--------------------------------------------------------------------------------------------------" << endl;
	a = 0;                                                                        // 最大边长相对误差
	for (int i = 0; i < A.LL_n; i++)
		if (a < A.LL[i].MS / A.LL[i].S)
		{
			a = A.LL[i].MS / A.LL[i].S;                                           // 找到边相对误差的最大值
			n = i;                                                                // 找到最弱边号
		}                                                                         // 以下输出最弱边信息
	ou.width(6); ou << A.LL[n].st.name;
	ou.width(9); ou << A.LL[n].ed.name;
	ou.width(13); ou << A.LL[n].A;
	ou.width(9); ou << A.LL[n].MA;
	ou.width(13); ou << setFloat(A.LL[n].S, 4);
	ou.width(8); ou << setFloat(A.LL[n].MS * 100, 3);
	ou.width(11); ou << setFloat(A.LL[n].S / A.LL[n].MS, 0);
	ou.width(8); ou << setFloat(A.LL[n].E * 100, 3);
	ou.width(8); ou << setFloat(A.LL[n].F * 100, 3);
	ou.width(12); ou << A.LL[n].T << endl;
	ou << "--------------------------------------------------------------------------------------------------" << endl << endl;
	// 7输出单位权中误差与多余观测信息
	ou << "                                 单位权中误差与多余观测信息" << endl;
	ou << "----------------------------------------------------------------------------------------------" << endl;
	if (A.angleNum)               // 若平面网有方向观测值，以方向观测值中误差作为单位权中误差
	{
		ou << "                                先验单位权中误差:  +-" << A.m0 * RHO << "″" << endl;
		ou << "                                后验单位权中误差:  +-" << setFloat(A.adjObject.m0 * RHO, 2) << "″" << endl;
	}
	else                          // 若网中无方向观测值，以1km边长测量中误差作为单位权中误差
	{
		ou << "                                先验单位权中误差:  +-" << setFloat(A.m0, 8) << " m/km" << endl;
		ou << "                                后验单位权中误差:  +-" << setFloat(A.adjObject.m0, 8) << " m/km" << endl;
	}
	ou << "                                多余观测值总数:    " << A.obsNum - 2 * (A.allPointsNum - A.fixPointsNum) << endl;
	ou << "                                平均多余观测值数:  " << setFloat((double)A.obsNum / 2 / (A.allPointsNum - A.fixPointsNum) - 1, 2) << endl;
	ou << "-----------------------------------------------------------------------------------------------------" << endl;
	// 8 控制网总体信息
	ou << "-----------------------------------------------------------------------------------------------------" << endl;
	ou << endl << "                                      " << A.netName << " 控制网统计数据" << endl;
	ou << endl << "          已知点数:       " << A.fixPointsNum << "                                 未知点数:      " << A.allPointsNum - A.fixPointsNum << endl;
	ou << "          固定方位角数:   " << A.fixAlpNum << "                                 固定边长数:      " << A.fixDisNum << endl;
	ou << "          方向观测值数:  " << A.angleNum << "                                 边长观测值数:  " << A.sideNum << endl;
	ou << "-----------------------------------------------------------------------------------------------------" << endl;
	return ou;
}

/* 平面控制网平差结果文件输出函数 */
bool PlaneNet::saveResultFile(string outfile)
{
	ofstream ou(outfile, ios::out);
	if (!ou)
	{
		cout << "平面网平差：不能打开保存文件:" << outfile << ",平差失败！" << endl;
		return false;
	}
	ou << *this;
	ou.close();
	return true;
}

/* 输入点名返回其对应的点号 */
int PlaneNet::findPointNo(string P_name)
{
	for (int k = 0; k < N; k++)
		if (P_name == Pt[k].name)                          // 与已有点名进行比较，若与某点点名相同
			return k;					                   // 返回该点号
	if (N > allPointsNum - 1)                              // 若点名已全部输入，但未找到该名 
		return -10000;				               	       // 返回错误点号
	Pt[N].name = P_name;				                   // 若点名未输完，将该点名赋给一个无名的未知点
	return N++;							                   // 返回该点号，并对已有名字的点数N自加一次 
}

/* 平面控制网平差主程序模块 */
bool PlaneNet::doAdj(string infile, string outfile)
{
	//1 文件输入控制网数据
	if (!fInData(infile))
		return false;                                      // 若数据输入失败，退出                          
	cout << "--------------------------平面控制网文件:" << infile << " 输入数据-------------------------" << endl;
	//2 平面网输入数据屏幕输出
	flag = false;
	cout << *this << endl;                                 // 屏幕输出文件数据                                       
	cout << "......正在进行平面控制网:" << netName << " 的平差计算，请稍等......" << endl;
	//3 未知点近似坐标的计算
	if (!setX0Y0())
		return false;                                      // 近似坐标计算失败，退出                                        
	//4 方向观测精度估算
	mo();                                                  // 可能的方相观测精度估算
	//5 迭代平差计算 	                                                          
	int time = 0;                                          // 迭代平差计算次数
	double a;                                              // 未知数改正数最大值     
	do {
		a = 0;                                             // 开始迭代计算
		time++;
		cout << "\n---------------------------------------------------------------------------" << endl;
		cout << "     **************************第 " << time << " 次平差计算***********************" << endl;
		//5.1 设置平差对象矩阵A、P、L阶数与数据
		setAdj();                                          // 根据X0计算观测值的近似边长、近似方位角->aa.A,aa.l
		//5.2 进行单次平差计算
		if (!doSingleAdj())
			return false;                                  // 计算未知坐标改正数与未知点坐标及其协方差阵                                  
		//5.3 得到最大未知数改正数
		for (int i = fixPointsNum * 2; i < allPointsNum * 2; i++)
			if (a < fabs(adjObject.X(i, 0)))
				a = fabs(adjObject.X(i, 0));	           // a为最大未知数改正数的绝对值            
	} while (a > calPrecision);							   // a若小于迭代限差，终止循环
	// 6 计算观测值协方差阵
	Mat AT = adjObject.A.transpose();
	AQAT = adjObject.A * adjObject.DXX * AT;
	flag = true;
	// 7 点位中误差与误差椭圆元素计算
	for (int i = fixPointsNum; i < allPointsNum; i++)
	{
		// 计算未知点的协方差阵（从DXX中提取对应部分）
		int idx = 2 * (i - fixPointsNum);  // 未知点在未知参数数组中的起始索引
		for (int h = 0; h < 2; h++)
			for (int l = 0; l < 2; l++)
				Pt[i].DXY(h, l) = adjObject.DXX(idx + h, idx + l);
		// 坐标中误差计算
		Pt[i].mX = sqrt(Pt[i].DXY(0, 0));
		Pt[i].mY = sqrt(Pt[i].DXY(1, 1));
		// 点位误差椭圆参数计算 
		double K = sqrt((Pt[i].DXY(0, 0) - Pt[i].DXY(1, 1)) * (Pt[i].DXY(0, 0) - Pt[i].DXY(1, 1))
			+ 4 * Pt[i].DXY(0, 1) * Pt[i].DXY(0, 1));
		Pt[i].mp = sqrt(Pt[i].mX * Pt[i].mX + Pt[i].mY * Pt[i].mY);
		Pt[i].E = sqrt(1 / 2.0 * (Pt[i].DXY(0, 0) + Pt[i].DXY(1, 1) + K));
		Pt[i].F = sqrt(1 / 2.0 * (Pt[i].DXY(0, 0) + Pt[i].DXY(1, 1) - K));
		double F2 = atan2(2 * Pt[i].DXY(0, 1), Pt[i].DXY(0, 0) - Pt[i].DXY(1, 1));
		if (F2 <= 0)
			F2 += 2 * PI;
		F2 /= 2.0;
		if (Pt[i].DXY(0, 1) > 0 && F2 > PI / 2.0 && F2 < PI
			|| Pt[i].DXY(0, 1)>0 && F2 > PI * 3 / 2.0 && F2 < 2 * PI)
			F2 += PI / 2.0;
		if (Pt[i].DXY(0, 1) < 0 && F2 < PI / 2.0 && F2>0
			|| Pt[i].DXY(0, 1) < 0 && F2 > PI && F2 < PI * 3 / 2.0)
			F2 += PI / 2.0;
		if (F2 >= 2 * PI)
			F2 -= 2 * PI;
		Pt[i].T = F2;
	}
	// 8 计算控制点间的相对中误差
	LL = new Side[allPointsNum * (allPointsNum - 1) / 2 + 1];               // 定义相对边数组
	LL_n = 0;
	// 获取未知点坐标协方差子矩阵（只包含未知点坐标部分）
	int unknownCoordsNum = 2 * (allPointsNum - fixPointsNum);
	Mat coordDXX(unknownCoordsNum);  // 未知点坐标协方差阵
	for (int i = 0; i < unknownCoordsNum; i++)
		for (int j = 0; j < unknownCoordsNum; j++)
			coordDXX(i, j) = adjObject.DXX(i, j);
	for (int i = fixPointsNum; i < allPointsNum; i++)                       // 未知点循环
		for (int j = 0; j < allPointsNum; j++)                              // 所有点循环
		{
			if (i == j || Pt[i].fixed == 0 && Pt[j].fixed == 0 && j < i)    // 未知点间的边不重复计算
				continue;
			LL[LL_n].st = Pt[i];
			LL[LL_n].ed = Pt[j];                                            // 以模拟观测的形式列出含未知点的边条件
			LL_n++;                                                         // 统计需要计算边的个数
		}
	for (int i = 0; i < LL_n; i++)                                          // 使用未知数协方差阵计算所有边相对精度
	{
		LL[i].calAS();                                                      // 计算坐标方位角与边长
		double s = LL[i].S;
		double ss = s * s;                                                  // 边长平方
		double dy = LL[i].ed.Y - LL[i].st.Y;                         // 坐标增量Y
		double dx = LL[i].ed.X - LL[i].st.X;
		double aki = dy / ss;
		double bki = -1 * dx / ss;
		Mat AA(4, 4);                                                // 列出边对所有未知参数的函数式
		AA.set0();
		AA(0, 0) = bki * s; AA(0, 1) = -aki * s;
		AA(0, 2) = aki * s; AA(0, 3) = -bki * s;                     // 边长对未知数的函数
		AA(1, 0) = aki;    AA(1, 1) = bki;
		AA(1, 2) = -aki;   AA(1, 3) = -bki;                          // 方位角对未知数的函数
		AA(2, 0) = -1;     AA(2, 2) = 1;                             // 计算坐标增量dx
		AA(3, 1) = -1;     AA(3, 3) = 1;                             // 计算坐标增量dy
		Mat AH = AA.transpose();                                     // 用于计算误差椭圆的E、F、T
		Mat DXX(4);                                                  // 列出边的协方差阵(点之间不相关)
		DXX.set0();
		// 获取起点坐标的协方差
		int stIdx = 2 * (LL[i].st.i - fixPointsNum);
		if (LL[i].st.fixed)
		{
			// 已知点协方差为0
			DXX(0, 0) = DXX(1, 1) = 0;
			DXX(0, 1) = DXX(1, 0) = 0;
		}
		else
		{
			DXX(0, 0) = coordDXX(stIdx, stIdx);
			DXX(0, 1) = DXX(1, 0) = coordDXX(stIdx, stIdx + 1);
			DXX(1, 1) = coordDXX(stIdx + 1, stIdx + 1);
		}
		// 获取终点坐标的协方差
		int edIdx = 2 * (LL[i].ed.i - fixPointsNum);
		if (LL[i].ed.fixed)
		{
			DXX(2, 2) = DXX(3, 3) = 0;
			DXX(2, 3) = DXX(3, 2) = 0;
		}
		else
		{
			DXX(2, 2) = coordDXX(edIdx, edIdx);
			DXX(2, 3) = DXX(3, 2) = coordDXX(edIdx, edIdx + 1);
			DXX(3, 3) = coordDXX(edIdx + 1, edIdx + 1);
		}
		Mat AQ = AA * DXX * AH;                                               // 边函数的协方差
		LL[i].MS = sqrt(AQ(0, 0));                                            // 计算边长精度
		LL[i].MA = sqrt(AQ(1, 1));                                            // 计算方位角中误差
		double  K = sqrt((AQ(2, 2) - AQ(3, 3)) * (AQ(2, 2) - AQ(3, 3))
			+ 4 * AQ(2, 3) * AQ(2, 3));
		LL[i].E = sqrt(1 / 2.0 * (AQ(2, 2) + AQ(3, 3) + K));                  // 计算相对误差椭圆长半轴
		LL[i].F = sqrt(1 / 2.0 * (AQ(2, 2) + AQ(3, 3) - K));                  // 计算相对误差椭圆短半轴
		double F2 = atan2(2 * AQ(2, 3), AQ(2, 2) - AQ(3, 3));                 // 计算相对误差椭圆长半轴方位角
		if (F2 <= 0) F2 += 2 * PI; F2 /= 2.0;
		if (AQ(2, 3) > 0 && F2 > PI / 2.0 && F2 < PI
			|| AQ(2, 3)>0 && F2 > PI * 3 / 2.0 && F2 < 2 * PI)  F2 += PI / 2.0;
		if (AQ(2, 3) < 0 && F2 < PI / 2.0 && F2>0
			|| AQ(2, 3) < 0 && F2 > PI && F2 < PI * 3 / 2.0)  F2 += PI / 2.0;
		if (F2 >= 2 * PI)   F2 -= 2 * PI;
		LL[i].T = F2;                                                         // 边相对误差椭圆长半轴方位角   
	}
	//9 平差结果文件保存
	if (!saveResultFile(outfile))
		return false;                                                       // 结果文件保存失败，退出                      
	//10 计算结束
	cout << "--------------------------平面控制网" << netName << "平差成功-------------------------" << endl;
	cout << endl << "平面网平差计算数据保存文件: " << outfile << endl << endl << "  文件内容如下：" << endl;
	cout << *this << endl;
	return true;                                                            // 计算成功
}