#include <iostream>
#include <math.h>
// 第8题
#include "8YZT.h"
//第12题
#include "12CJ.h"
// 第17题
#include "17DFM_HD.h"
// 第18题
#include "18FWJJS.h"
// 第19题
#include "19ZBZS.h"
// 第24题
#include "24DX_SJGC.h"
// 第25题
#include "25WF_SJGC.h"
using namespace std;

int main()
{
    // 第7题
    float x, y;
    cout << "输入x的值：";
    cin >> x;
    if (x == 0)
    {
        cout << "输入错误，x不能为0" << endl;
    }
    else
    {
        y = sqrt(fabs(powf(cos(x), 3) * powf(sin(2 * x), 5) - tan(5 / x)));
        cout << "y=" << y << endl;
    }

    // 第8题
	double R, H;
	cout << "圆柱体容器的半径：";
	cin >> R;
	cout << "圆柱体容器的高度：";
	cin >> H;
	YZ A;
	A.R = R;    
	A.H = H;
	double S = YZT_S(A);
	double V = YZT_V(A);
	cout << "体积=" << V << endl;
	cout << "表面积=" << S << endl;

    // 第12题
    //整型计算
    int x1 = multiply(3);
    cout << "x1=" << x1 << endl;
    int x2 = multiply(4,7);
    cout << "x2=" << x2 << endl;
     
    //浮点型计算
    double x3 = multiply(3.23);
    cout << "x3=" << x3 << endl;
    double x4 = multiply(4.25, 2.48);
    cout << "x4=" << x4 << endl;
    double x5 = multiply(2.47,8.48,6.71);
    cout << "x5=" << x5 << endl;

    // 第17题
    //角度转化到弧度
    double deg1, rad1;
    cout << "输入角度值：";
    cin >> deg1;
    rad1 = DFM_HD(deg1);
    cout << "该角度对应的弧度：" << rad1 << endl;
    // 弧度转化到角度
    double deg2, rad2;
    cout << "输入弧度值：";
    cin >> rad2;
    deg2 = HD_DFM(rad2);
    cout << "该弧度对应的角度：" << deg2 << endl;

    // 第18题
    double dx, dy;
    cout << "输入坐标增量dx：";
    cin >> dx;
    cout << "输入坐标增量dy：";
    cin >> dy;
    double ang;
    ang = Afa(dx, dy);
    cout << "该坐标增量对应的的坐标方位角为：" << ang << endl;

    // 第19题
    double D, a, dx, dy;
    cout << "输入边长D、方位角a（角度）的值：";
    cin >> D >> a;
    CL_ZHS(D, a, dx, dy);
    cout << "dx=" << dx << endl;
    cout << "dy=" << dy << endl;

    // 第24题
    double S, a, h_yq, h_lj, dh;
    cout << "输入两点间的水平距离S、竖直角a（角度）:";
    cin >> S >> a;
    cout << "仪器高与镜高的值：";
    cin >> h_yq >> h_lj;
    dh = DX_SJGC(S, a, h_yq, h_lj);
    cout << "两点间高差dh=：" << dh << endl;
    
    // 第25题
    double h1, D;
    cout << "输入两点间的水平距离D、起点高程h1:";
    cin >> D >> h1;
    // 往测数据
    double a_w, yq_w, lj_w;
    cout << "输入往测竖直角a、仪器高、棱镜高:";
    cin >> a_w >> yq_w >> lj_w;
    // 返测数据
    double a_f, yq_f, lj_f;
    cout << "输入返测竖直角a、仪器高、棱镜高:";
    cin >> a_f >> yq_f >> lj_f;
    // 较差计算
    double H;
    H = WF_SJGC(h1, D, a_w, yq_w, lj_w, a_f, yq_f, lj_f);
    cout << "终点高程为：" << H << endl;
}