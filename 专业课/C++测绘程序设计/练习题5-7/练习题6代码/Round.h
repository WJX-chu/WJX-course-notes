#pragma once
#include "LmtCdtAdj.h"
#include "CPoint2D.h"

class Round
{
private:
    // 1. 输入数据
    int n;                    // 拟合计算点个数
    CPoint2D* Pt;             // 测量点动态数组（类对象数组）

    // 2. 平差模型
    LmtCdtAdj aa;             // 平差模型对象

    // 3. 计算结果
    double D;                 // 圆曲线方程参数 D
    double E;                 // 圆曲线方程参数 E
    double F;                 // 圆曲线方程参数 F
    double x0;                // 圆心x坐标
    double y0;                // 圆心y坐标
    double R;                 // 圆半径
    Mat DEF;                  // D,E,F参数的协方差阵

public:
    Round();
    bool fileread(string infilename);     // 读入文件数据
    void Set_robust(bool, double = 0.05); // 抗差估计开关
    bool Cal();                           // 参数计算
    bool Resultsave(string outfilename);  // 计算结果保存
    ~Round() { delete[] Pt; }             // 释放动态内存数据
};