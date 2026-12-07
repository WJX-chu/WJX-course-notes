#if !defined(CHDADJ_LOOPS_H__INCLUDED_)       // LOOPS.h 文件
#define CHDADJ_LOOPS_H__INCLUDED_
#include <iostream>
#include <fstream>
#include <string.h>
#include <stdlib.h>
using namespace std;

class X_F_C_Point                             // 点类
{
public:
	string name;                              // 点名
	int  pnum;                                // 点号
	bool IsInNet;                             // 是否已在控制网中
	X_F_C_Point() { IsInNet = false; pnum = -100; }
};

class X_F_C_Range
{
public:
	X_F_C_Point* startpt;                     // 起点
	X_F_C_Point* endpt;                       // 终点
	int Rnum;                                 // 边号
	bool direct;                              // 正反向（以闭合环中第一条边的前进方向为准）
	bool treeflag;                            // true是树枝，false为余枝
	double length;                            // 边长度
	X_F_C_Range();
};

X_F_C_Range::X_F_C_Range()
{
	startpt = endpt = NULL;
	Rnum = -100;
	direct = true;
	treeflag = false;                           // 树枝
	length = 0;
}


class Ring                                    // 最小独立环类
{
public:
	int n;                                    // 环中边的个数
	X_F_C_Range* Line;                       // 定义独立环的所有边
	double length;                            // 环的总长度
	Ring(int t = 1);                            // 定义独立环，至少含一条边
	void setn(int t);                         // 设置环的边数
	void print_Ring();                        // 打印独立环  
	~Ring();
	bool AddX_F_C_Range(X_F_C_Range& ran);    // 在环中添加边
private:
	bool Setflag;                             // 搜索成功标志
};

void Ring::setn(int t)
{
	n = t;
	if (Setflag)
	{
		delete[]Line;
		Line = NULL;
	}
	Line = new X_F_C_Range[n];
	Setflag = true;                              // 确定了一个环            
}

Ring::~Ring()
{
	delete[]Line;
}

Ring::Ring(int t)
{
	Setflag = false;
	setn(t);
}

bool Ring::AddX_F_C_Range(X_F_C_Range& ran)
{
	X_F_C_Range* ra = new X_F_C_Range[n];
	for (int i = 0; i < n; i++)
		ra[i] = Line[i];
	delete[] Line;
	Line = NULL;
	Line = new X_F_C_Range[n + 1];
	for (int i = 0; i < n; i++)
		Line[i] = ra[i];
	Line[n] = ran;
	n++;
	return true;
}

class Loops                                   // 闭合环搜索类
{
public:
	bool CAL_file(string filename);            // 使用文件数据进行计算
	Loops(int Pnum = 2, int rangnum = 2);      // 定义一个基本搜索
	~Loops();                                  // 释放动态内存空间
	//在函数中应用的函数如下：
	void Set_Num(int Pnum = 1, int rangnum = 1);    // 定义点数组、边数组与独立环数组大小
	bool In_Range(string Stp_name, string Endp_name, double length);  // 输入一条边
	void Find_rings();                         // 搜索所有最小独立环
	void Print_Rings();                        // 输出所有最小独立环

	int Ringnum;                               // 最小独立环数
	Ring* rings;                               // 最小独立环数组
private:
	int Ptname_num(string name);            // 返回点名对应的点号
	void Find_Tree();	                    // 搜索最小独立树
	void Print_tree();                      // 输出最小独立树
	int find_short_path(X_F_C_Range& ran, Ring& ring);                      // 找与一条边ran相关联的最小独立环ring
	int find_short_path(string startp_name, string endp_name, Ring& ring);  // 找与两个点名相关联的最小独立环ring
	bool In_Point(string name);             // 输入一个点
	bool Setflag;                           // 数组定义成功标志
	int Rangnum;                            // 边数
	int Ptnum;                              // 点数 
	X_F_C_Point* Pt;	                    // 点数组
	X_F_C_Range* rangs;                     // 边数组
	int ii;                                 // 已有名字的点个数
	int jj;                                 // 已经输入的边个数
};

bool Loops::In_Point(string name)             // 输入一个点
{
	if (!Setflag)                             // 若未定义点数组，退出
		return false;
	if (ii > 0)                               // 若已有输入点            
		for (int i = 0; i < ii; i++)          // 进行对已有点的点名比较
			if (Pt[i].name == name)           // 若与已有点名相同
				return false;                 // 退出
	if (ii > Ptnum - 1) return false;         // 若点数组已满退出
	Pt[ii].name = name;                       // 将新点名存入点数组
	Pt[ii].pnum = ii;                         // 点号设置
	Pt[ii].IsInNet = false;                   // 点未入网（用于生成树计算）
	ii++;                                     // 准备输下一个点
	return true;
}

bool Loops::In_Range(string Stp_name, string Endp_name, double length)   // 输入一条边
{
	In_Point(Stp_name);
	In_Point(Endp_name);

	int num = Ptname_num(Stp_name);
	if (num == -100) return false;
	rangs[jj].startpt = &(Pt[num]);

	num = Ptname_num(Endp_name);
	if (num == -100) return false;
	rangs[jj].endpt = &(Pt[num]);

	rangs[jj].length = length;
	rangs[jj].Rnum = jj;
	rangs[jj].treeflag = false;

	jj++;
	if (jj > Rangnum) return false;
	return true;
}

Loops::~Loops()
{
	delete[]Pt;
	delete[]rings;
	delete[]rangs;
}

Loops::Loops(int Pnum, int rangnum)
{
	Setflag = false;
	Set_Num(Pnum, rangnum);
	if (Pnum == 2 && rangnum == 2 || Pnum == 0 && rangnum == 0)
		Ringnum = 0;
	jj = 0;
}

void Loops::Set_Num(int Pnum, int rangnum)
{
	if (Setflag)
	{
		delete[]Pt;
		delete[]rings;
		delete[]rangs;
		Pt = NULL; rings = NULL; rangs = NULL;
	}
	ii = 0;
	Ptnum = Pnum;
	Rangnum = rangnum;
	Ringnum = rangnum - Pnum + 1;
	Pt = new X_F_C_Point[Pnum];
	rings = new Ring[Ringnum];
	rangs = new X_F_C_Range[rangnum];
	Setflag = true;
}

bool Loops::CAL_file(string filename)
{
	ifstream in(filename, ios::_Nocreate);
	if (!in) return false;
	in >> Ptnum >> Rangnum;
	Set_Num(Ptnum, Rangnum);

	for (int i = 0; i < Rangnum; i++)                // 输入点
	{
		char name[20];
		int num;

		in >> name;
		In_Point(name);
		num = Ptname_num(name);
		if (num == -100)
			return false;
		rangs[i].startpt = &(Pt[num]);

		in >> name;
		In_Point(name);
		num = Ptname_num(name);
		if (num == -100)
			return false;
		rangs[i].endpt = &(Pt[num]);

		in >> rangs[i].length;
		rangs[i].Rnum = i;
		rangs[i].treeflag = false;
	}

	in.close();
	Find_rings();                             // 搜索最小独立环
	return true;
}

int Loops::Ptname_num(string name)
{
	for (int i = 0; i < Ptnum; i++)
	{
		if (Pt[i].name == name)
			return i;
	}
	cout << " Loops::Ptname_num(char *name) error ： 检查点名错误！" << endl;
	exit(0);
}

void Loops::Find_Tree()                       // 最小生成树
{
	// 设置最短边两端点入网
	bool all = true;
	int ii = 0;
	double MINS = 1E+15;
	for (int k = 0; k < Ptnum; k++)
		Pt[k].IsInNet = false;             // 所有点不在网中
	for (int i = 0; i < Rangnum; i++)
	{
		rangs[i].treeflag = false;         // 所有边不在网中
		if (rangs[i].length < MINS)
		{
			MINS = rangs[i].length;
			ii = i;
		}
	}

	rangs[ii].startpt->IsInNet = true;
	rangs[ii].endpt->IsInNet = true;
	rangs[ii].treeflag = true;
	do                                    //用边将所有点联入网
	{
		ii = 0;
		MINS = 1E+15;
		for (int i = 0; i < Rangnum; i++)
		{
			if (rangs[i].length < MINS &&
				rangs[i].startpt->IsInNet == true &&
				rangs[i].endpt->IsInNet == false)
			{
				MINS = rangs[i].length;
				ii = i;
			}

			if (rangs[i].length < MINS &&
				rangs[i].startpt->IsInNet == false &&
				rangs[i].endpt->IsInNet == true)
			{
				MINS = rangs[i].length;
				ii = i;
			}
		}

		if (rangs[ii].startpt->IsInNet == false
			&& rangs[ii].endpt->IsInNet == true)
		{
			rangs[ii].treeflag = true;
			rangs[ii].startpt->IsInNet = true;
		}
		if (rangs[ii].endpt->IsInNet == false
			&& rangs[ii].startpt->IsInNet == true)
		{
			rangs[ii].treeflag = true;
			rangs[ii].endpt->IsInNet = true;
		}

		for (int i = 0; i < Ptnum; i++)
			if (Pt[i].IsInNet == false)
			{
				all = true;
				goto Z;
			}
		all = false;
	Z:;
	} while (all);
	// 入网复原
	for (int i = 0; i < Ptnum; i++)
		Pt[i].IsInNet = false;

	// 余枝赋值给独立环首 
	int yz = 0;
	for (int i = 0; i < Rangnum; i++)
		if (rangs[i].treeflag != true)
		{
			rings[yz].Line[0] = rangs[i];
			rings[yz].Line[0].direct = true;
			yz++;
		}
}

int Loops::find_short_path(string startp_name, string endp_name, Ring& ri)
{
	X_F_C_Range ran;
	ran.startpt = &(Pt[Ptname_num(startp_name)]);
	ran.endpt = &(Pt[Ptname_num(endp_name)]);
	return find_short_path(ran, ri);
}

int Loops::find_short_path(X_F_C_Range& ran, Ring& ri)
{
	for (int k = 0; k < Ptnum; k++)
		Pt[k].IsInNet = false;
	ran.startpt->IsInNet = true;

	ri.Line[0] = ran;
	ri.length = ran.length;

	int* Li = new int[Ptnum];
	int* Layer = new int[Ptnum];

	for (int i = 0; i < Ptnum; i++)
		Layer[i] = -1;
	Layer[ran.startpt->pnum] = 0;

	int ii = 0;
	while (1)
	{
		for (int i = 0; i < Rangnum; i++)
		{
			if (rangs[i].treeflag == false) continue;
			int k1 = rangs[i].startpt->pnum;          // 起点号
			int k2 = rangs[i].endpt->pnum;            // 终点号
			int L1 = Layer[k1];                       // 起点联网标志
			int L2 = Layer[k2];                       // 终点联网标志

			if (L1 == ii && L2 < 0)                   // 起点联网
			{
				Layer[k2] = ii + 1;                   // 终点入网
				Li[k2] = i;
				rangs[i].direct = false;
			}

			if (L1 < 0 && L2 == ii)                   // 终点联网
			{
				Layer[k1] = ii + 1;                   // 起点入网
				Li[k1] = i;
				rangs[i].direct = true;
			}
		}
		if (Layer[ran.endpt->pnum] > 0) break;
		ii++;
	};

	int k = ran.endpt->pnum;
	do
	{
		int kk = Li[k];
		ri.AddX_F_C_Range(rangs[kk]);
		ri.length += rangs[kk].length;
		if (rangs[kk].endpt == ran.startpt || rangs[kk].startpt == ran.startpt)
			break;
		if (rangs[kk].direct == true)
			k = rangs[kk].endpt->pnum;
		else
			k = rangs[kk].startpt->pnum;
	} while (1);

	delete[]Li;
	Li = NULL;
	delete[]Layer;
	Layer = NULL;
	return ri.n;
}

void Loops::Find_rings()
{
	Find_Tree();// 生成树 
	int yz = 0;
	do
	{
		int minr = Rangnum + 10;
		double mins = 1E+12;
		int ii = 0;
		for (int i = 0; i < Rangnum; i++)
		{
			if (rangs[i].treeflag == true)
				continue;
			Ring ri;
			int r = find_short_path(rangs[i], ri);
			if (r < minr || (r == minr && ri.length < mins))
			{
				minr = r;
				mins = ri.length;
				ii = i;
			}
		}                                        // 找到最小构成边
		find_short_path(rangs[ii], rings[yz]);   // 找到最小独立环
		rangs[ii].treeflag = true;
		yz++;                                    // 余枝
	} while (yz < Ringnum);
}

void Loops::Print_Rings()
{
	cout << endl;
	for (int k = 0; k < Ringnum; k++)
	{
		cout << " 最小独立环 ：" << k + 1 << endl;
		rings[k].print_Ring();
	}
}

void Ring::print_Ring()
{
	for (int i = 0; i < n; i++)
	{
		cout << "   " << Line[i].startpt->name << " "
			<< Line[i].endpt->name << "  " << Line[i].length;
		if (Line[i].direct == true)
			cout << "  -->" << endl;
		else
			cout << "  <--" << endl;
	}
	cout << "    长度：" << length << endl << endl;
}

void Loops::Print_tree()                        // 输出最小生成树
{
	cout << " 树结构：" << endl;
	for (int i = 0; i < Rangnum; i++)
		if (rangs[i].treeflag == true)
			cout << "  树枝： " << rangs[i].startpt->name << "  "
			<< rangs[i].endpt->name << "  " << rangs[i].length << endl;
	cout << endl;
}
# endif