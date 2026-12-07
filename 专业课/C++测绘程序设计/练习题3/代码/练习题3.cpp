#include <iostream>
#include <iomanip>
#include "Circle.h"
#include "YZT.h"
#include "TXZG.h"
#include "CFX.h"
#include "CFT.h"
#include "ZFT.h"
#include "CFTRQ.h"
#include "Object.h"
#include "Vector.h"
#include "YZTRQ.h"
#include <fstream>
#include <string>
#include "Lines.h"
#include "YL.h"
using namespace std;

int main()
{
    //圆
    Circle c(5.0);
    cout << "半径为5的圆" << endl;
    c.print();

    //圆柱体
    YZT yzt(10, 5);
    cout << "半径为10，高度为5的圆柱体" << endl;
    yzt.print();

    //同心直管
    TXZG txzg(5, 3, 10);
    cout << "外半径5，内半径3，高度10的同心直管" << endl;
    txzg.print();

    //长方形
    CFX cfx(10, 5);
    cout << "长为10，宽为5的长方形" << endl;
    cfx.print();

    //长方体
    CFT cft(10, 5, 7);
    cout << "长为10，宽为5，高为7的长方体" << endl;
    cft.print();

    //正方体
    ZFT zft(9);
    cout << "边长为9的正方体" << endl;
    zft.print();

    //等厚度长方体容器
    CFTRQ cftrq(20, 15, 9, 1.5);
    cout << "长为20，宽为15，高为9，厚度为1.5的长方体容器" << endl;
    cftrq.print();

    // 立体对象输出
    const int NUM_OBJECTS = 6; //定义立体类的动态指针数组
    Object* objects[NUM_OBJECTS];

    //创建不同的立体对象
    objects[0] = new YZT(8, 5); //圆柱体
    objects[1] = new CFT(14, 5, 6); //长方体
    objects[2] = new CFT(23, 6, 2); //长方体
    objects[3] = new ZFT(10); //正方体
    objects[4] = new ZFT(6); //正方体
    objects[5] = new ZFT(9); //正方体

    //计算并输出所有立体对象的表面积与体积
    cout << "序号 表面积\t体积" << endl;
    for (int i = 0; i < NUM_OBJECTS; ++i)
    {
        cout << i + 1 << "    " 
            << fixed << setprecision(2) //保留两位小数
            << objects[i]->BMJ() << "\t" 
            << objects[i]->TJ() << defaultfloat << endl;
    }
    cout << endl;

    //释放内存
    for (int i = 0; i < NUM_OBJECTS; ++i)
    {
        delete objects[i];
    }

    //向量运算
    Vector a(3.4, 5.1, 7.8), b(-4.9, 7.2, -2.6);
    cout << "a = ";
    a.print();
    cout << "b = ";
    b.print();
    Vector C1, C2, C3;
    C1 = a + b;
    C2 = a - b;
    C3 = a * b;
    cout << "C1 = a + b = ";
    C1.print();
    cout << "C2 = a - b = ";
    C2.print();
    cout << "C3 = a * b = ";
    C3.print();
    cout << endl;

    //圆柱体封闭容器
    YZTRQ yztrq(10, 15, 2.5);
    cout << "半径为10，高为15，厚度为1.5的圆柱体容器" << endl;
    yztrq.print();

    //多边形周长计算
    streamsize original = cout.precision();
    cout.precision(10);
    Lines A;
    // 由文本文件“折线.txt”读入A数据
    A.file_read("折线.txt"); 
    for (int i = 0; i < A.Get_n(); i++)
    {
        cout << "   第" << i + 1 << "条边数据:" << endl;
        A.Show_Range(i); // 输出每条边的信息
    }
    cout << "   多边形的总边数为：" << A.Get_n() << endl;
    cout << "   多边形的总长度为：" << A.perimeter() << endl;
    cout << endl;
    cout.precision(original); //恢复原始精度

    // 哑铃
    YL yl(10, 3, 5, 20);
    yl.print();
    return 0;
}