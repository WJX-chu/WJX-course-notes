//不需要测试的题目需要注释掉，否则会报错
#include "4.h"
void main()
{
	cout.precision(10);         // 屏幕输出时保留10位有效数字
	GPSNet GG;                  // 定义GPS网平差对象GG
	GG.setRobust(false);        // 最小二乘平差
	GG.doAdj("算例数据/4gps.txt", "计算结果/4gps经典平差结果.txt");
	GG.setRobust(true, 0.01);   // 抗差迭代计算阈值采用0.01
	GG.doAdj("算例数据/4gps.txt", "计算结果/4gps抗差估计0.01.txt");
}

#include "7.h"
void main()
{
    cout.precision(10);         // 屏幕输出时保留10位有效数字
    GPSNet GG;
    GG.setRobust(false);        // 最小二乘平差
    GG.doAdj("算例数据/7gps.txt", "计算结果/7gps经典平差结果.txt");
 	GG.setRobust(true, 0.01);   // 抗差迭代计算阈值采用0.01
    GG.doAdj("算例数据/7gps.txt", "计算结果/7gps抗差估计0.01.txt");
}