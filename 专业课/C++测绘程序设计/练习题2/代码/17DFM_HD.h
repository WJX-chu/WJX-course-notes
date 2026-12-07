#pragma once
#include <iostream>
using namespace std;
#define PI 3.141592653

// 弧度制--角度制
double HD_DFM(double HD)
{
    // 弧度转角度
    double angle = HD * 180.0 / PI;
    // 提取度、分、秒
    int deg = (int)floor(angle);
    double min = (angle - deg) * 60.0;
    int minutes = (int)round(min);
    double sec = (min - minutes) * 60.0;
    return deg + minutes / 100.0 + sec / 10000.0;
}

// 角度制--弧度制
double DFM_HD(double DFM) 
{
    // 提取度、分、秒
    int deg = (int)floor(DFM);
    double a = DFM - deg;
    int min = (int)round(a * 100.0);
    double sec = (a * 100.0 - min) * 100.0;
    if (min >= 60.0 || sec >= 60.0)
    {
        cout << "Error. Please check your input." << endl;
        return 0;
    }
    else
    {
        // 转换为十进制角度
        double angle = deg + min / 60.0 + sec / 3600.0;
        return angle * PI / 180.0;
    }
}