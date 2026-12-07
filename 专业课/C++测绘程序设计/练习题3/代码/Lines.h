#pragma once
#include "Line.h"
#include "Point.h"

class Lines          // 平面折线类
{                             
	private:
		int n;                            // 闭合图形中的点数，边数为n
		Point* Pt;                        // 点动态数组
		Line* Li;                         // 边动态数组(相邻点构成边)
	public:
		Lines() { n = 0; }                // 缺省构造函数
		Lines(int n);                     // 构造函数
		~Lines();                         // 析构函数
		bool file_read(string filename);  // 文件读入数据，定义动态数组
		double perimeter();               // 计算闭合图形周长
		bool Show_Range(int i);           // 输出第i条边的信息(i从0开始)
		int Get_n() { return n; }         // 返回闭合图形的边数
};

Lines::Lines(int n)
{
	this->n = n;
	if (n > 0) {
		Pt = new Point[n];
		Li = new Line[n];
	}
}

Lines::~Lines()
{
	if (n > 0)
	{
		delete[]Pt;
		delete[]Li;
	}
}

bool Lines::file_read(string filename)  // 文件读入数据
{
	ifstream in(filename, ios::_Nocreate);
	if (!in) 
		return false;
	in >> n;
	Pt = new Point[n];
	Li = new Line[n];
	string name;
	double x, y;
	for (int i = 0; i < n; i++)
	{
		in >> name >> x >> y;
		Pt[i].SetName(name);
		Pt[i].SetData(x, y);
	}
	in.close();

	for (int i = 0; i < n - 1; i++)
		Li[i] = Line(Pt[i], Pt[i + 1]);
	Li[n - 1] = Line(Pt[n - 1], Pt[0]);  //闭合边
	return true;
}

double Lines::perimeter()                  // 计算闭合图形周长
{
	double S = 0;
	for (int i = 0; i < n; i++)
		S += Li[i].Dist();
	return S;
}

bool Lines::Show_Range(int i)           // 输出第i条边的信息
{
	if (i >= n) return false;       // 若范围超限，退出函数
	Li[i].ShowRange();                  // 输出第i号边
	return true;
}