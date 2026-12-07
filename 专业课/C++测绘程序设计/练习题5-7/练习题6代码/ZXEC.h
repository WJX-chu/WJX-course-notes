#pragma once
#include "Mat.h"
#include <string>
#include <fstream>
#include <iostream>
using namespace std;

class ZXEC
{
private:
    int m;                      // 观测值个数
    int t;                      // 固定参数个数
    int r;                      // 随机参数个数
    Mat B;                      // 固定参数设计矩阵 (m×t)
    Mat G;                      // 随机参数设计矩阵 (m×r)
    Mat L;                      // 观测值向量 (m×1)
    Mat D_Delta;                // 观测噪声协方差阵 (m×m)
    Mat D_S;                    // 随机参数协方差阵 (r×r)
    Mat X_hat;                  // 固定参数估计值 (t×1)
    Mat S_hat;                  // 随机参数估计值 (r×1)
    Mat D_XX;                   // 固定参数协方差阵 (t×t)
    Mat D_SS;                   // 随机参数协方差阵 (r×r)
    Mat V;                      // 观测值残差 (m×1)
    double sigma0;              // 单位权中误差
    Mat D_L;                    // 观测值协方差阵 (m×m)
    Mat D_L_inv;                // 观测值协方差阵的逆
    bool buildD_L();            // 构建观测值协方差阵
    bool calculate();           // 最小二乘配置计算
public:
    ZXEC();                                             // 构造函数 
    ZXEC(int obs_n, int fixed_n, int random_n);
    ~ZXEC() {}                                          // 析构函数
    void setSize(int obs_n, int fixed_n, int random_n); // 初始化设置
    bool readData(string filename);                     // 从文件读取数据
    bool solve();                                       // 平差计算
    void printResult();                                 // 屏幕显示结果
    bool saveResult(string filename);                   // 文件保存结果
};