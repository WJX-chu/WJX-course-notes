#pragma once
#include "Mat.h"

class JJPC
{
private:
    int n;              // 未知参数个数
    int m;              // 观测值个数
    Mat A;              // 系数阵 (m × n)
    Mat P;              // 权阵 (m × m)
    Mat L;              // 常数项 (m × 1)
    Mat X;              // 未知参数 (n × 1)
    double sigma0;      // 单位权中误差
    Mat Qxx;            // 未知参数的协因数阵 (n × n)
    Mat Dxx;            // 未知参数的协方差阵 (n × n)
public:
    void file_in_data(string filename); // 数据文件输入：读取 n, A, P, L
    void CAL(); // 间接平差计算
    void file_save_result(string filename); // 计算结果文件保存
};