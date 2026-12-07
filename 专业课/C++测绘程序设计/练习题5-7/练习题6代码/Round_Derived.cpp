#include "Round_Derived.h"
#include <cmath>

Round_Derived::Round_Derived() : LmtCdtAdj()
{
    n = 0;
    Pt = nullptr;
    D = E = F = 0;
    x0 = y0 = R = 0;
}

bool Round_Derived::fileread(string infilename)
{
    ifstream in(infilename);
    if (!in) return false;

    in >> n;
    if (n < 3) return false;

    Pt = new CPoint2D[n];

    string name;
    double x, y;
    for (int i = 0; i < n; i++)
    {
        in >> name >> x >> y;
        Pt[i].setPoint(name, x, y);
    }

    in.close();
    return true;
}

void Round_Derived::Set_robust(bool true_false, double XC)
{
    setRobust(true_false);      // 直接调用基类成员函数
    setIteCdt(XC);              // 直接调用基类成员函数
}

bool Round_Derived::Cal()
{
    // 圆曲线方程: x^2 + y^2 + Dx + Ey + F = 0
    // 误差方程: v = D*x + E*y + F + (x^2 + y^2)
    // 未知参数为 D, E, F (共3个)

    if (n == 3)
    {
        // 3个点时，直接求解（无需平差）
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
        if (!A_inv.isValid())
            return false;

        Mat X = A_inv * L;
        D = X(0, 0);
        E = X(1, 0);
        F = X(2, 0);

        // 设置协方差阵为0（无法估计精度）
        DEF.setRowsCols(3, 3);
        DEF.set0();

        // 计算圆心和半径
        x0 = -D / 2.0;
        y0 = -E / 2.0;
        double temp = D * D + E * E - 4.0 * F;
        R = (temp > 0) ? sqrt(temp) / 2.0 : -1;

        return true;
    }

    // n > 3时，使用平差计算
    // 直接调用基类的setMatsRowsCols设置矩阵阶数
    setMatsRowsCols(n, 3);      // 直接调用基类成员函数

    // 设置权阵为单位阵
    P.setUnitMat();             // 直接访问基类成员变量P

    // 直接设置基类的A矩阵和l向量
    for (int i = 0; i < n; i++)
    {
        double x = Pt[i].getX();
        double y = Pt[i].getY();

        A(i, 0) = x;            // 直接访问基类成员变量A
        A(i, 1) = y;
        A(i, 2) = 1;

        l(i, 0) = -(x * x + y * y);  // 直接访问基类成员变量l
    }

    // 调用基类的平差计算函数
    if (!doAdj()) return false;

    // 从基类的X中提取计算结果
    D = X(0, 0);                // 直接访问基类成员变量X
    E = X(1, 0);
    F = X(2, 0);
    DEF = DXX;                  // 直接访问基类成员变量DXX

    // 计算圆心坐标和半径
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

bool Round_Derived::Resultsave(string outfilename)
{
    ofstream ou(outfilename);
    ou.precision(7);
    if (!ou) return false;

    // 文件输出
    ou << "  1、圆曲线参数计算测量点个数：" << n << endl;
    ou << "  2、拟合点坐标数据：" << endl;
    for (int i = 0; i < n; i++)
        ou << "    " << Pt[i].getName() << "   " << Pt[i].getX() << "   " << Pt[i].getY() << endl;

    // 直接调用基类的getRobust()和getIteCdt()
    if (getRobust())
        ou << "  3、圆曲线参数计算结果(抗差估计，" << getIteCdt() << ")：" << endl;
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

    // 屏幕输出
    cout << "  1、圆曲线参数计算测量点个数：" << n << endl;
    cout << "  2、拟合点坐标数据：" << endl;
    for (int i = 0; i < n; i++)
        cout << "    " << Pt[i].getName() << "   " << Pt[i].getX() << "   " << Pt[i].getY() << endl;

    if (getRobust())
        cout << "  3、圆曲线参数计算结果(抗差估计，" << getIteCdt() << ")：" << endl;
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