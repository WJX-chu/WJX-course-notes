#pragma once
#include "LmtCdtAdj.h"
#include "Angle.h"
#include <string>
using namespace std;

class Coordinate3D_Approx 
{
public:
    Coordinate3D_Approx();
    string name;           // 点名
    double X0;             // 原坐标系x坐标
    double Y0;             // 原坐标系y坐标
    double Z0;             // 原坐标系z坐标
    double X1;             // 新坐标系x坐标
    double Y1;             // 新坐标系y坐标
    double Z1;             // 新坐标系z坐标
    bool fix;              // 是否重合点
    double mP;             // 转换点位误差
    Mat DPP;               // 转换后点位协方差阵
};

/* 近似模型空间三维坐标转换类 */
class Coordinate3DTransforApprox 
{
public:
    bool fInData(string filename);                                  // 文件输入转换数据
    bool cal();                                                     // 转换参数计算与坐标转换
    bool fileOut(string resultfile);                                // 文件保存计算结果
    bool transfor3DCoordinateApprox(string infile, string outfile); // 文件对文件数据处理
    void setRobust(bool t_f, double m1_m0 = LmtCdtAdj::getIteCdt());// 设置抗差估计
    void getParameters(double& dX, double& dY, double& dZ,
        double& ex, double& ey, double& ez, double& k);             // 获取转换参数
    Coordinate3DTransforApprox();
    ~Coordinate3DTransforApprox();
private:
    bool calParameter();                        // 转换参数计算（近似模型）
    void transfor(Coordinate3D_Approx& P);      // 单点坐标转换
    int fixPointsNum;                           // 重合点个数
    int traPointsNum;                           // 转换点个数
    Coordinate3D_Approx* fixPts;                // 重合点动态数组
    Coordinate3D_Approx* transforPts;           // 转换点动态数组
    LmtCdtAdj adjObject;                        // 转换参数平差模型
    Mat X;                                      // 转换模型（七参数）
    Mat DXX;                                    // 转换模型协方差矩阵
    double m0;                                  // 平差单位权中误差
    // 转换参数
    double dX, dY, dZ;                          // 平移参数
    double ex, ey, ez;                          // 旋转参数（弧度）
    double k;                                   // 尺度缩放系数
};

/* 三维坐标类构造函数 */
Coordinate3D_Approx::Coordinate3D_Approx()
{
    name = "";
    X0 = Y0 = Z0 = X1 = Y1 = Z1 = mP = UNK;
    fix = false;
    DPP.setRowsCols(3, 3);
}

/* 构造函数 */
Coordinate3DTransforApprox::Coordinate3DTransforApprox() 
{
    fixPointsNum = traPointsNum = 0;
    DXX.setRowsCols(7, 7);
    X.setRowsCols(7, 1);
    dX = dY = dZ = ex = ey = ez = k = 0;
}

/* 析构函数 */
Coordinate3DTransforApprox::~Coordinate3DTransforApprox() 
{
    if (fixPointsNum) delete[] fixPts;
    if (traPointsNum) delete[] transforPts;
    fixPts = NULL;
    transforPts = NULL;
}

/* 设置抗差估计 */
void Coordinate3DTransforApprox::setRobust(bool true_or_false, double m1_m0) 
{
    adjObject.setRobust(true_or_false);
    if (true_or_false)
        adjObject.setIteCdt(m1_m0);
}

/* 获取转换参数 */
void Coordinate3DTransforApprox::getParameters(double& dX, double& dY, double& dZ,
    double& ex, double& ey, double& ez, double& k) 
{
    dX = this->dX;
    dY = this->dY;
    dZ = this->dZ;
    ex = this->ex;
    ey = this->ey;
    ez = this->ez;
    k = this->k;
}

/* 文件输入转换数据 */
bool Coordinate3DTransforApprox::fInData(string filename) 
{
    if (fixPointsNum) 
        delete[] fixPts;
    if (traPointsNum) 
        delete[] transforPts;
    fixPts = transforPts = NULL;
    fixPointsNum = traPointsNum = 0;
    ifstream in(filename, ios::_Nocreate);
    if (!in) 
    {
        cout << "近似模型坐标转换错误:输入数据文件 " << filename << " 不存在！" << endl;
        return false;
    }
    in >> fixPointsNum;
    in >> traPointsNum;
    fixPts = new Coordinate3D_Approx[fixPointsNum];
    transforPts = new Coordinate3D_Approx[traPointsNum];
    // 设置平差对象相关矩阵阶数（每个重合点3个方程，7个未知数）
    adjObject.setMatsRowsCols(3 * fixPointsNum, 7);
    // 输入重合点数据
    for (int i = 0; i < fixPointsNum; i++) 
        in >> fixPts[i].name >> fixPts[i].X0 >> fixPts[i].Y0 >> fixPts[i].Z0
            >> fixPts[i].X1 >> fixPts[i].Y1 >> fixPts[i].Z1;
    // 输入转换点数据
    for (int i = 0; i < traPointsNum; i++) 
        in >> transforPts[i].name >> transforPts[i].X0 >> transforPts[i].Y0 >> transforPts[i].Z0;
    in.close();
    // 屏幕输出原始数据
    cout << "***********近似模型空间三维坐标系坐标转换文件：" << filename << " 原始数据***********" << endl;
    cout << endl << "    1.重合点数:" << fixPointsNum << endl;
    cout << "    2.转换点数:" << traPointsNum << endl;
    cout << endl << "    3.重合点数据：" << endl;
    cout << "     点名         X(old)          Y(old)          Z(old)         "
        << " X(new)          Y(new)          Z(new) " << endl;
    for (int i = 0; i < fixPointsNum; i++) 
    {
        cout.width(8); cout << fixPts[i].name;
        cout.width(16); cout << fixPts[i].X0;
        cout.width(16); cout << fixPts[i].Y0;
        cout.width(16); cout << fixPts[i].Z0;
        cout.width(16); cout << fixPts[i].X1;
        cout.width(16); cout << fixPts[i].Y1;
        cout.width(16); cout << fixPts[i].Z1 << endl;
    }
    cout << "    4.转换点数据：" << endl;
    cout << "     点名         X(old)          Y(old)          Z(old) " << endl;
    for (int i = 0; i < traPointsNum; i++)
    {
        cout.width(8); cout << transforPts[i].name;
        cout.width(16); cout << transforPts[i].X0;
        cout.width(16); cout << transforPts[i].Y0;
        cout.width(16); cout << transforPts[i].Z0 << endl;
    }
    return true;
}

/* 近似模型转换参数平差计算 */
bool Coordinate3DTransforApprox::calParameter() 
{
    // 1.设置权阵为单位阵
    adjObject.P.setUnitMat();
    // 初始化转换参数（用于迭代）
    dX = dY = dZ = 0;
    ex = ey = ez = 0;
    k = 0;
    // 2.近似模型误差方程：V = A * [dX dY dZ ex ey ez m]^T - l
    for (int i = 0; i < fixPointsNum; i++) 
    {
        double X0 = fixPts[i].X0;
        double Y0 = fixPts[i].Y0;
        double Z0 = fixPts[i].Z0;
        double X1 = fixPts[i].X1;
        double Y1 = fixPts[i].Y1;
        double Z1 = fixPts[i].Z1;
        // 误差方程系数矩阵A（近似模型）
        // 对于X坐标方程
        adjObject.A(3 * i, 0) = 1;      // dX系数
        adjObject.A(3 * i, 1) = 0;      // dY系数
        adjObject.A(3 * i, 2) = 0;      // dZ系数
        adjObject.A(3 * i, 3) = 0;      // ex系数
        adjObject.A(3 * i, 4) = -Z0;    // ey系数
        adjObject.A(3 * i, 5) = Y0;     // ez系数
        adjObject.A(3 * i, 6) = X0;     // m系数
        // 对于Y坐标方程
        adjObject.A(3 * i + 1, 0) = 0;
        adjObject.A(3 * i + 1, 1) = 1;
        adjObject.A(3 * i + 1, 2) = 0;
        adjObject.A(3 * i + 1, 3) = Z0;     // ex系数
        adjObject.A(3 * i + 1, 4) = 0;      // ey系数
        adjObject.A(3 * i + 1, 5) = -X0;    // ez系数
        adjObject.A(3 * i + 1, 6) = Y0;     // m系数
        // 对于Z坐标方程
        adjObject.A(3 * i + 2, 0) = 0;
        adjObject.A(3 * i + 2, 1) = 0;
        adjObject.A(3 * i + 2, 2) = 1;
        adjObject.A(3 * i + 2, 3) = -Y0;    // ex系数
        adjObject.A(3 * i + 2, 4) = X0;     // ey系数
        adjObject.A(3 * i + 2, 5) = 0;      // ez系数
        adjObject.A(3 * i + 2, 6) = Z0;     // m系数
        // 常数项
        adjObject.l(3 * i, 0) = X1 - X0;
        adjObject.l(3 * i + 1, 0) = Y1 - Y0;
        adjObject.l(3 * i + 2, 0) = Z1 - Z0;
    }
    // 3.平差计算
    if (!adjObject.doAdj()) 
    {
        cout << "近似模型转换参数平差计算失败！" << endl;
        return false;
    }
    // 4.提取转换参数
    dX = adjObject.X(0, 0);
    dY = adjObject.X(1, 0);
    dZ = adjObject.X(2, 0);
    ex = adjObject.X(3, 0);
    ey = adjObject.X(4, 0);
    ez = adjObject.X(5, 0);
    k = adjObject.X(6, 0);
    m0 = adjObject.m0;
    DXX = adjObject.DXX;
    // 5.保存转换参数到矩阵
    X(0, 0) = dX; X(1, 0) = dY; X(2, 0) = dZ;
    X(3, 0) = ex; X(4, 0) = ey; X(5, 0) = ez; X(6, 0) = k;
    return true;
}

/* 单点坐标转换（近似模型） */
void Coordinate3DTransforApprox::transfor(Coordinate3D_Approx& P) 
{
    double X0 = P.X0, Y0 = P.Y0, Z0 = P.Z0;
    // 近似模型坐标转换公式
    P.X1 = dX + (1 + k) * (X0 + ez * Y0 - ey * Z0);
    P.Y1 = dY + (1 + k) * (-ez * X0 + Y0 + ex * Z0);
    P.Z1 = dZ + (1 + k) * (ey * X0 - ex * Y0 + Z0);
    // 计算转换点协方差阵
    Mat A(3, 7);
    A(0, 0) = 1; A(0, 1) = 0; A(0, 2) = 0;
    A(0, 3) = 0; A(0, 4) = -(1 + k) * Z0; A(0, 5) = (1 + k) * Y0;
    A(0, 6) = X0 + ez * Y0 - ey * Z0;
    A(1, 0) = 0; A(1, 1) = 1; A(1, 2) = 0;
    A(1, 3) = (1 + k) * Z0; A(1, 4) = 0; A(1, 5) = -(1 + k) * X0;
    A(1, 6) = -ez * X0 + Y0 + ex * Z0;
    A(2, 0) = 0; A(2, 1) = 0; A(2, 2) = 1;
    A(2, 3) = -(1 + k) * Y0; A(2, 4) = (1 + k) * X0; A(2, 5) = 0;
    A(2, 6) = ey * X0 - ex * Y0 + Z0;
    P.DPP = A * DXX * A.transpose();
    P.mP = sqrt(P.DPP.trace());
}

/* 坐标转换计算 */
bool Coordinate3DTransforApprox::cal() 
{
    // 1 转换参数计算
    if (!calParameter()) 
    {
        cout << "近似模型空间直角坐标系转换计算错误: 转换参数计算失败！" << endl;
        return false;
    }
    // 2 坐标转换
    for (int i = 0; i < traPointsNum; i++)
        transfor(transforPts[i]);
    return true;
}

/* 文件保存计算结果 */
bool Coordinate3DTransforApprox::fileOut(string resultfile)
{
    ofstream ou(resultfile);
    if (!ou) 
    {
        cout << "近似模型空间三维坐标转换错误：不能打开保存文件：" << resultfile << "!" << endl;
        return false;
    }
    ou << "**********************************近似模型坐标转换原始数据************************************" << endl;
    ou << endl << "    1.重合点数:" << fixPointsNum << endl;
    ou << "    2.转换点数:" << traPointsNum << endl;
    ou << endl << "    3.重合点数据：" << endl;
    ou.precision(11);
    ou << "     点名         X(old)          Y(old)          Z(old)         "
        << " X(new)          Y(new)          Z(new) " << endl;
    for (int i = 0; i < fixPointsNum; i++) 
    {
        ou.width(8);  ou << fixPts[i].name;
        ou.width(16); ou << fixPts[i].X0;
        ou.width(16); ou << fixPts[i].Y0;
        ou.width(16); ou << fixPts[i].Z0;
        ou.width(16); ou << fixPts[i].X1;
        ou.width(16); ou << fixPts[i].Y1;
        ou.width(16); ou << fixPts[i].Z1 << endl;
    }
    ou << "    4.转换点数据：" << endl;
    ou << "     点名         X(old)          Y(old)          Z(old) " << endl;
    for (int i = 0; i < traPointsNum; i++)
    {
        ou.width(8); ou << transforPts[i].name;
        ou.width(16); ou << transforPts[i].X0;
        ou.width(16); ou << transforPts[i].Y0;
        ou.width(16); ou << transforPts[i].Z0 << endl;
    }
    if (adjObject.getRobust())
        ou << "**********************近似模型转换参数(抗差估计：|m1-m0|/m1<=" << adjObject.getIteCdt() << ")************************" << endl;
    else
        ou << "***************************************近似模型转换参数**************************************" << endl;
    ou << endl << "     X轴坐标平移量dX：" << dX << endl;
    ou << "     Y轴坐标平移量dY：" << dY << endl;
    ou << "     Z轴坐标平移量dZ：" << dZ << endl;
    ou << "     尺度缩放系数k= " << 1 + k << endl;
    Angle An; An.secDigitNum = 8;
    An = ex; ou << "     坐标系旋转参数εx：" << An << endl;
    An = ey; ou << "     坐标系旋转参数εy：" << An << endl;
    An = ez; ou << "     坐标系旋转参数εz：" << An << endl;
    ou << endl << "     转换参数计算单位权中误差 m0: +-" << m0 << endl;
    ou << endl << "     转换参数协方差阵DXX: " << endl;
    ou << DXX << endl << endl;
    ou << "*************************************近似模型坐标转换结果*************************************" << endl;
    ou << endl << "     点名         X(old)          Y(old)          Z(old) "
        << "         X(new)          Y(new)          Z(new) " << endl;
    for (int i = 0; i < traPointsNum; i++) 
    {
        ou.width(8); ou << transforPts[i].name;
        ou.width(16); ou << transforPts[i].X0;
        ou.width(16); ou << transforPts[i].Y0;
        ou.width(16); ou << transforPts[i].Z0;
        ou.width(16); ou << transforPts[i].X1;
        ou.width(16); ou << transforPts[i].Y1;
        ou.width(16); ou << transforPts[i].Z1 << endl;
        ou << "      转换点位误差： +-" << transforPts[i].mP << endl;
    }
    // 屏幕输出
    if (adjObject.getRobust())
        cout << "**********************近似模型转换参数(抗差估计：|m1-m0|/m1<=" << adjObject.getIteCdt() << ")************************" << endl;
    else
        cout << "***************************************近似模型转换参数**************************************" << endl;
    cout << endl << "     X轴坐标平移量dX：" << dX << endl;
    cout << "     Y轴坐标平移量dY：" << dY << endl;
    cout << "     Z轴坐标平移量dZ：" << dZ << endl;
    cout << "     尺度缩放系数k= " << 1 + k << endl;
    An = ex; cout << "     坐标系旋转参数εx：" << An << endl;
    An = ey; cout << "     坐标系旋转参数εy：" << An << endl;
    An = ez; cout << "     坐标系旋转参数εz：" << An << endl;
    cout << endl << "     转换参数计算单位权中误差 m0: +-" << m0 << endl;
    cout << "***************************近似模型空间三维坐标系坐标转换成功!****************************" << endl;
    return true;
}

/* 文件对文件数据处理 */
bool Coordinate3DTransforApprox::transfor3DCoordinateApprox(string infile, string outfile)
{
    if (!fInData(infile)) return false;
    if (!cal()) return false;
    if (!fileOut(outfile)) return false;
    return true;
}