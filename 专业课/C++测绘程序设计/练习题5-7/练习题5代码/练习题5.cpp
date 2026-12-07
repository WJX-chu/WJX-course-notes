#include <iostream>
#include <fstream>
#include <string>
#include "JJPC.h"
#include "DXBHC.h"
#include "Mat.h"
using namespace std;

int main()
{
    //第9题
    JJPC jjpc;
    jjpc.file_in_data("data.txt");// 读取数据文件
    jjpc.CAL();// 间接平差计算
    jjpc.file_save_result("data_res.txt");// 保存结果

    //第10题
    DXBHC dxbhc;
    dxbhc.readData("traverse_data.txt"); // 读取数据
    dxbhc.calcAngleClosure(); // 计算角度闭合差
    dxbhc.checkAngleClosure(); // 角度闭合差检验
    dxbhc.distributeAngleError(); // 分配角度闭合差
    dxbhc.calcAzimuth(); // 计算各边坐标方位角
    dxbhc.outputResult("traverse_result.txt"); // 输出结果
    cout << endl;

    //第11题
    cout << "========== 测试矩阵是否可逆 ==========" << endl;
    Mat A(2, 2);
    A(0, 0) = 1;  A(0, 1) = 2;
    A(1, 0) = 3;  A(1, 1) = 4;
    cout << "矩阵A：" << endl << A;
    if (A.isInvertible())
        cout << "该矩阵可逆" << endl;
    else
        cout << "该矩阵不可逆" << endl;
    cout << endl;

    Mat B(2, 2);
    B(0, 0) = 1;  B(0, 1) = 2;
    B(1, 0) = 2;  B(1, 1) = 4;
    cout << "矩阵B：" << endl << B;
    if (B.isInvertible())
        cout << "该矩阵可逆" << endl;
    else
        cout << "该矩阵不可逆" << endl;

    return 0;
}