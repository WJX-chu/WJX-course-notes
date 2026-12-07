#include <iostream>
#include <fstream>
#include "JJPC.h"
using namespace std;

// 数据文件输入格式：
// 第一行：n m
// m 行 n 列：系数阵 A
// m 行 m 列：权阵 P
// m 行 1 列：常数项 L
void JJPC::file_in_data(string filename)
{
    ifstream in(filename);

    in >> n >> m; // 未知参数个数n和观测值个数m

    // 设置矩阵阶数
    A.setRowsCols(m, n);
    P.setRowsCols(m, m);
    L.setRowsCols(m, 1);

    in >> A; // 系数阵 A
    in >> P; // 权阵 P
    in >> L; // 常数项 L

    in.close();
}

// 间接平差计算
void JJPC::CAL()
{
    // 1. 检查秩亏（系数阵列满秩）
    if (A.rank() != n)
    {
        cout << "误差：系数阵A列不满秩，无法求解！" << endl;
    }

    // 2. 计算法方程 Nbb = A^T * P * A
    Mat AT = A.transpose();          // A^T (n × m)
    Mat Nbb = AT * P * A;            // Nbb (n × n)

    // 3. 计算法方程常数项 W = A^T * P * L
    Mat W = AT * P * L;              // W (n × 1)

    // 4. 解算未知参数 X = Nbb^(-1) * W
    if (Nbb.det() == 0)
    {
        cout << "误差：法方程系数阵奇异，无法求逆！" << endl;
    }
    X = Nbb.inverse() * W;           // X (n × 1)

    // 5. 计算改正数 V = A * X - L
    Mat V = A * X - L;               // V (m × 1)

    // 6. 计算单位权中误差 sigma0 = sqrt(V^T * P * V / (m - n))
    Mat Vt = V.transpose();          // V^T (1 × m)
    Mat VtPV = Vt * P * V;           // V^T * P * V (1 × 1)
    double vpv = VtPV(0, 0);         // 标量值
    int r = m - n;                   // 自由度
    if (r <= 0)
    {
        cout << "误差：自由度不足（m ≤ n），无法计算单位权中误差！" << endl;
    }
    sigma0 = sqrt(vpv / r);

    // 7. 计算未知参数的协因数阵 Qxx = Nbb^(-1)
    Qxx = Nbb.inverse();

    // 8. 计算未知参数的协方差阵 Dxx = sigma0^2 * Qxx
    Dxx = Qxx * (sigma0 * sigma0);
}

// 保存计算结果到文件
void JJPC::file_save_result(string filename)
{
    ofstream on(filename);
    on << "========== 间接平差计算结果 ==========" << endl;
    on << "1. 未知参数个数 n： " << n << endl;
    on << "2. 观测值个数 m：   " << m << endl;
    on << "3. 自由度 r = m - n：" << (m - n) << endl;
    on << endl;

    on << "4. 系数阵 A（" << m << "×" << n << "）：" << endl << A << endl;
    on << "5. 权阵 P（" << m << "×" << m << "）：" << endl << P << endl;
    on << "6. 常数项 L（" << m << "×1）：" << endl << L << endl;
    on << endl;

    on << "7. 未知参数解 X（" << n << "×1）：" << endl << X << endl;
    on << "8. 单位权中误差 sigma0：" << sigma0 << endl;
    on << "9. 未知参数协因数阵 Qxx（" << n << "×" << n << "）：" << endl << Qxx << endl;
    on << "10. 未知参数协方差阵 Dxx（" << n << "×" << n << "）：" << endl << Dxx << endl;
    on.close();

    // 输出
    cout << "\n========== 间接平差计算结果 ==========" << endl;
    cout << "未知参数个数 n：" << n << "，观测值个数 m：" << m << "，自由度：" << (m - n) << endl;
    cout << "未知参数解 X：" << endl << X << endl;
    cout << "单位权中误差 sigma0：" << sigma0 << endl;
    cout << "未知参数协方差阵 Dxx：" << endl << Dxx << endl;
}