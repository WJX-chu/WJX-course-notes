#include "Round.h"

Round::Round()
{
    n = 0;
    Pt = nullptr;
    D = E = F = 0;
    x0 = y0 = R = 0;
}

bool Round::fileread(string infilename)
{
    ifstream in(infilename);
    if (!in) return false;      // 文件不存在或无法打开
    in >> n;                    // 输入拟合计算点个数
    if (n < 3) return false;    // 至少需要3个点才能确定一个圆
    Pt = new CPoint2D[n];       // 建立测量点动态数组
    string name;
    double x, y;
    for (int i = 0; i < n; i++)
    {
        in >> name >> x >> y;
        Pt[i].setPoint(name, x, y);   // 使用成员函数设置点数据
    }
    in.close();
    return true;
}

void Round::Set_robust(bool true_false, double XC)
{
    aa.setRobust(true_false);   // 打开或关闭抗差开关
    aa.setIteCdt(XC);           // 设置迭代终止条件
}

bool Round::Cal()
{
    // 圆曲线方程: x^2 + y^2 + Dx + Ey + F = 0
    // 误差方程: v = D*x + E*y + F + (x^2 + y^2)
    // 即: v = x*D + y*E + 1*F + (x^2 + y^2)
    // 未知参数为 D, E, F (共3个)
    // 常数项 l = -(x^2 + y^2)

    if (n == 3)
    {
        double x1 = Pt[0].getX(), y1 = Pt[0].getY();
        double x2 = Pt[1].getX(), y2 = Pt[1].getY();
        double x3 = Pt[2].getX(), y3 = Pt[2].getY();
        Mat A(3, 3);
        Mat L(3, 1);
        A(0, 0) = x1; A(0, 1) = y1; A(0, 2) = 1;
        A(1, 0) = x2; A(1, 1) = y2; A(1, 2) = 1;
        A(2, 0) = x3; A(2, 1) = y3; A(2, 2) = 1;
        L(0, 0) = -(x1 * x1 + y1 * y1);
        L(1, 0) = -(x2 * x2 + y2 * y2);
        L(2, 0) = -(x3 * x3 + y3 * y3);
        Mat A_inv = A.inverse();
        if (!A_inv.isValid()) return false;
        Mat X = A_inv * L;
        D = X(0, 0);
        E = X(1, 0);
        F = X(2, 0);
        DEF.setRowsCols(3, 3);
        DEF.set0();
        x0 = -D / 2.0;
        y0 = -E / 2.0;
        double temp = D * D + E * E - 4.0 * F;
        if (temp < 0)
        {
            R = -1;
            return false;
        }
        R = sqrt(temp) / 2.0;
        return true;
    }

    aa.setMatsRowsCols(n, 3);   // 设置平差相关矩阵阶数（s=0）
    aa.P.setUnitMat();          // 权阵设为单位阵（等精度观测）
    for (int i = 0; i < n; i++)
    {
        double x = Pt[i].getX();
        double y = Pt[i].getY();

        // 误差方程系数矩阵 A: [x, y, 1]
        aa.A(i, 0) = x;
        aa.A(i, 1) = y;
        aa.A(i, 2) = 1;

        // 常数项 l = -(x^2 + y^2)
        aa.l(i, 0) = -(x * x + y * y);
    }
    if (!aa.doAdj()) return false;   // 平差失败
    // 提取计算结果
    D = aa.X(0, 0);
    E = aa.X(1, 0);
    F = aa.X(2, 0);
    DEF = aa.DXX;                    // 保存协方差阵
    // 计算圆心坐标和半径
    // 圆心: (-D/2, -E/2)
    // 半径: sqrt(D^2 + E^2 - 4F) / 2
    x0 = -D / 2.0;
    y0 = -E / 2.0;
    double temp = D * D + E * E - 4.0 * F;
    if (temp < 0)
    {
        // 理论上temp应大于0，若小于0说明拟合结果有问题
        R = -1;
        return false;
    }
    R = sqrt(temp) / 2.0;
    return true;
}

bool Round::Resultsave(string outfilename)
{
    ofstream ou(outfilename);
    ou.precision(7);
    if (!ou) return false;
    // 1. 文件输出
    ou << "  1、圆曲线参数计算测量点个数：" << n << endl;
    ou << "  2、拟合点坐标数据：" << endl;
    for (int i = 0; i < n; i++)
        ou << "    " << Pt[i].getName() << "   " << Pt[i].getX() << "   " << Pt[i].getY() << endl;
    if (aa.getRobust())
        ou << "  3、圆曲线参数计算结果(抗差估计，" << aa.getIteCdt() << ")：" << endl;
    else
        ou << "  3、圆曲线参数计算结果(经典平差)：" << endl;
    ou << "    圆曲线方程：x^2 + y^2 + Dx + Ey + F = 0" << endl;
    ou << "    D = " << D << endl;
    ou << "    E = " << E << endl;
    ou << "    F = " << F << endl;
    ou << "  4、圆心坐标及半径：" << endl;
    ou << "    圆心 x0 = " << x0 << endl;
    ou << "    圆心 y0 = " << y0 << endl;
    ou << "    半径 R  = " << R << endl;
    ou << "  5、D,E,F参数协方差矩阵：" << endl;
    ou << DEF << endl;
    ou.close();

    // 2. 屏幕输出
    cout << "  1、圆曲线参数计算测量点个数：" << n << endl;
    cout << "  2、拟合点坐标数据：" << endl;
    for (int i = 0; i < n; i++)
        cout << "    " << Pt[i].getName() << "   " << Pt[i].getX() << "   " << Pt[i].getY() << endl;
    if (aa.getRobust())
        cout << "  3、圆曲线参数计算结果(抗差估计，" << aa.getIteCdt() << ")：" << endl;
    else
        cout << "  3、圆曲线参数计算结果(经典平差)：" << endl;
    cout << "    圆曲线方程：x^2 + y^2 + Dx + Ey + F = 0" << endl;
    cout << "    D = " << D << endl;
    cout << "    E = " << E << endl;
    cout << "    F = " << F << endl;
    cout << "  4、圆心坐标及半径：" << endl;
    cout << "    圆心 x0 = " << x0 << endl;
    cout << "    圆心 y0 = " << y0 << endl;
    cout << "    半径 R  = " << R << endl;
    cout << "  5、D,E,F参数协方差矩阵：" << endl;
    cout << DEF << endl;
    return true;
}