#pragma once
#define PI 3.141592653

//定义圆柱体结构体
struct YZ
{
    double R;
    double H;
};
//定义函数计算圆柱体表面积和体积
double YZT_S(YZ A)
{
    return 2 * PI * A.R * (A.R + A.H);
}

double YZT_V(YZ B)
{
    return PI * B.R * B.R * B.H;
}