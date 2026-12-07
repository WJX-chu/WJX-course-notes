#pragma once
#include"LmtCdtAdj.h"
#include<string>
using namespace std;

struct Point
{
    string name;                            // 点名
    double x;                               // 测量点的x坐标
    double y;                               // 测量点的y坐标
};

class Liner 
{
private:
    int n;                                // 拟合计算点个数
    Point* Pt;                            // 测量点动态数组
    LmtCdtAdj aa;                         // 平差模型对象
    double a;                             // 直线斜率参数
    double b;                             // 直线位置参数
    Mat Dab;                              // a,b参数的协方差阵
public:
    bool fileread(string infilename);     // 读入文件数据
    void Set_robust(bool, double = 0.05);   // 抗差估计开关
    bool Cal();                           // 参数计算
    bool Resultsave(string outfilename);  // 计算结果保存
    ~Liner() { delete[]Pt; }               // 释放动态内存数据
};