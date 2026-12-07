#pragma once
#include "Angle.h"

class DXBHC 
{
public:
    DXBHC();                                  // 构造函数
    ~DXBHC();                                 // 析构函数
    void readData(string filename);           // 读取数据文件
    void calcAngleClosure();                  // 计算角度闭合差
    void checkAngleClosure();                 // 角度闭合差检验
    void distributeAngleError();              // 分配角度闭合差
    void calcAzimuth();                       // 计算各边坐标方位角
    void outputResult(string filename);       // 输出结果
private:
    int n;                                    // 导线边数（转折角个数）
    double* interiorAngles;                   // 观测内角值（角度制）
    Angle* adjustedAngles;                    // 平差后内角
    double* azimuths;                         // 各边坐标方位角（弧度）
    double angleClosure;                      // 角度闭合差（秒）
    double angleClosureLimit;                 // 角度闭合差限差（秒）
};