#include "ZXEC.h"

// 构造函数
ZXEC::ZXEC()
{
    m = t = r = 0;
    sigma0 = 1.0;
}

ZXEC::ZXEC(int obs_n, int fixed_n, int random_n)
{
    setSize(obs_n, fixed_n, random_n);
    sigma0 = 1.0;
}

// 初始化设置
void ZXEC::setSize(int obs_n, int fixed_n, int random_n)
{
    m = obs_n;                     // 观测值个数
    t = fixed_n;                   // 固定参数个数
    r = random_n;                  // 随机参数个数
    B.setRowsCols(m, t);           // 固定参数设计矩阵 (m×t)
    G.setRowsCols(m, r);           // 随机参数设计矩阵 (m×r)
    L.setRowsCols(m, 1);           // 观测值向量 (m×1)
    D_Delta.setRowsCols(m, m);     // 观测噪声协方差阵 (m×m)
    D_S.setRowsCols(r, r);         // 随机参数协方差阵 (r×r)
    X_hat.setRowsCols(t, 1);       // 固定参数估计值 (t×1)
    S_hat.setRowsCols(r, 1);       // 随机参数估计值 (r×1)
    D_XX.setRowsCols(t, t);        // 固定参数协方差阵 (t×t)
    D_SS.setRowsCols(r, r);        // 随机参数协方差阵 (r×r)
    V.setRowsCols(m, 1);           // 观测值残差 (m×1)
    D_L.setRowsCols(m, m);         // 观测值协方差阵 (m×m)
    D_L_inv.setRowsCols(m, m);     // 观测值协方差阵的逆
}

// 构建观测值协方差阵
bool ZXEC::buildD_L()
{
    if (m <= 0) return false;
    D_L = D_Delta;
    if (r > 0)
    {
        Mat G_DS = G * D_S;
        Mat G_DS_GT = G_DS * G.transpose();
        D_L = D_L + G_DS_GT;
    }
    return D_L.isValid();
}

// 最小二乘配置计算
bool ZXEC::calculate()
{
    // 构建观测值协方差阵DL
    if (!buildD_L())
    {
        cout << "错误：构建观测值协方差阵失败！" << endl;
        return false;
    }

    // 计算DL的逆矩阵
    D_L_inv = D_L.inverse();

    // 计算固定参数估计值
    Mat Bt = B.transpose();
    Mat Bt_DL_inv = Bt * D_L_inv;
    Mat N = Bt_DL_inv * B;          // 法方程系数阵
    Mat N_inv = N.inverse();
    Mat U = Bt_DL_inv * L;          // 法方程常数项
    X_hat = N_inv * U;              // 固定参数估计值

    // 计算固定参数协方差阵
    D_XX = N_inv;

    // 计算随机参数估计值
    if (r > 0)
    {
        Mat L_minus_BX = L - (B * X_hat);
        Mat Gt = G.transpose();
        Mat DL_inv_LBX = D_L_inv * L_minus_BX;
        Mat Gt_DL_inv_LBX = Gt * DL_inv_LBX;
        S_hat = D_S * Gt_DL_inv_LBX;    // 随机参数估计值

        // 计算随机参数协方差阵
        Mat Gt_DL_inv = Gt * D_L_inv;
        Mat Gt_DL_inv_G = Gt_DL_inv * G;
        Mat D_S_Gt_DL_inv_G = D_S * Gt_DL_inv_G;
        D_SS = D_S - D_S_Gt_DL_inv_G;

        // 计算观测值残差
        V = L - (B * X_hat) - (G * S_hat);
    }
    else
    {
        // 无随机参数时
        V = L - (B * X_hat);
    }

    // 计算单位权中误差
    Mat Vt = V.transpose();
    Mat Vt_DL_inv_V = Vt * D_L_inv * V;
    if (Vt_DL_inv_V.isValid())
    {
        double vpv = Vt_DL_inv_V(0, 0);
        int df = m - t;              // 自由度
        if (df > 0 && vpv > 0)
            sigma0 = sqrt(vpv / df);
        else
            sigma0 = 0;
    }
    return true;
}

// 数据读取
bool ZXEC::readData(string filename)
{
    ifstream in(filename);
    if (!in)
    {
        cout << "无法打开文件: " << filename << endl;
        return false;
    }
    // 阶数
    in >> m >> t >> r;
    setSize(m, t, r);
    cout << "\n正在从文件 " << filename << " 读取数据..." << endl;
    // B矩阵
    cout << "读取 B 矩阵 (" << m << "×" << t << ")" << endl;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < t; j++)
            in >> B(i, j);
    // G矩阵
    if (r > 0)
    {
        cout << "读取 G 矩阵 (" << m << "×" << r << ")" << endl;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < r; j++)
                in >> G(i, j);
    }
    // L向量
    cout << "读取 L 向量 (" << m << "×1)" << endl;
    for (int i = 0; i < m; i++)
        in >> L(i, 0);
    // D_Delta矩阵
    cout << "读取 D_Delta 矩阵 (" << m << "×" << m << ")" << endl;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            in >> D_Delta(i, j);
    // D_S矩阵
    if (r > 0)
    {
        cout << "读取 D_S 矩阵 (" << r << "×" << r << ")" << endl;
        for (int i = 0; i < r; i++)
            for (int j = 0; j < r; j++)
                in >> D_S(i, j);
    }
    in.close();
    cout << "数据读取完成！" << endl;
    return true;
}

// 平差计算
bool ZXEC::solve()
{
    cout << "\n正在执行最小二乘配置计算..." << endl;
    bool success = calculate();
    if (success)
        cout << "计算成功！" << endl;
    else
        cout << "计算失败！" << endl;
    return success;
}

// 屏幕显示结果
void ZXEC::printResult()
{
    cout << "      最小二乘配置计算结果" << endl;
    cout << "\n【基本信息】" << endl;
    cout << "  观测值个数 m = " << m << endl;
    cout << "  固定参数个数 t = " << t << endl;
    cout << "  随机参数个数 r = " << r << endl;
    cout << "\n【固定参数估计值】" << endl;
    for (int i = 0; i < t; i++)
        cout << "  X[" << i + 1 << "] = " << X_hat(i, 0) << endl;
    if (r > 0)
    {
        cout << "\n【随机参数估计值】" << endl;
        for (int i = 0; i < r; i++)
            cout << "  S[" << i + 1 << "] = " << S_hat(i, 0) << endl;
    }
    cout << "\n【固定参数协方差阵 D_XX】" << endl;
    for (int i = 0; i < t; i++)
    {
        cout << "  ";
        for (int j = 0; j < t; j++)
            cout << D_XX(i, j) << "  ";
        cout << endl;
    }
    if (r > 0)
    {
        cout << "\n【随机参数协方差阵 D_SS】" << endl;
        for (int i = 0; i < r; i++)
        {
            cout << "  ";
            for (int j = 0; j < r; j++)
                cout << D_SS(i, j) << "  ";
            cout << endl;
        }
    }
    cout << "\n【观测值残差 V】" << endl;
    for (int i = 0; i < m; i++)
        cout << "  V[" << i + 1 << "] = " << V(i, 0) << endl;
    cout << "\n【单位权中误差】σ0 = " << sigma0 << endl;
    cout << "========================================\n" << endl;
}

// 文件保存结果
bool ZXEC::saveResult(string filename)
{
    ofstream ou(filename);
    ou.precision(8);
    ou << "========================================" << endl;
    ou << "      最小二乘配置计算结果" << endl;
    ou << "========================================" << endl;
    ou << "\n【基本信息】" << endl;
    ou << "观测值个数 m = " << m << endl;
    ou << "固定参数个数 t = " << t << endl;
    ou << "随机参数个数 r = " << r << endl;
    ou << "\n【固定参数估计值】" << endl;
    for (int i = 0; i < t; i++)
        ou << "X[" << i + 1 << "] = " << X_hat(i, 0) << endl;
    if (r > 0)
    {
        ou << "\n【随机参数估计值】" << endl;
        for (int i = 0; i < r; i++)
            ou << "S[" << i + 1 << "] = " << S_hat(i, 0) << endl;
    }
    ou << "\n【固定参数协方差阵 D_XX】" << endl;
    for (int i = 0; i < t; i++)
    {
        for (int j = 0; j < t; j++)
            ou << D_XX(i, j) << "  ";
        ou << endl;
    }
    if (r > 0)
    {
        ou << "\n【随机参数协方差阵 D_SS】" << endl;
        for (int i = 0; i < r; i++)
        {
            for (int j = 0; j < r; j++)
                ou << D_SS(i, j) << "  ";
            ou << endl;
        }
    }
    ou << "\n【观测值残差 V】" << endl;
    for (int i = 0; i < m; i++)
        ou << "V[" << i + 1 << "] = " << V(i, 0) << endl;
    ou << "\n【单位权中误差】σ0 = " << sigma0 << endl;
    ou << "========================================" << endl;
    ou.close();
    cout << "结果已保存到 " << filename << endl;
    return true;
}