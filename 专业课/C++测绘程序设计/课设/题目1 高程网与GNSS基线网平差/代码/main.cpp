#include"HeightNet.h"
#include"GPSNet.h"
#include<iostream>
using namespace std;

void main()
{
	// 高程网
	HeightNet h1, h2, h3;
	h1.setRobust(false);
	h1.doAdj("算例数据/水准网.txt", "平差结果/水准网经典平差结果.txt");
	h2.setRobust(false);
	h2.doAdj("算例数据/三角高程网.txt", "平差结果/三角高程网经典平差结果.txt");
	h3.setRobust(true, 0.05);
	h3.doAdj("算例数据/水准网2.txt", "平差结果/水准网2抗差估计结果.txt");

	// GPS基线网
	GPSNet g1, g2, g3;
	g1.setRobust(false);
	g1.doAdj("算例数据/GPS网.txt", "平差结果/GPS网经典平差结果.txt");
	g2.setRobust(false);
	g2.doAdj("算例数据/GPS城市网.txt", "平差结果/GPS城市网经典平差结果.txt");
	g3.setRobust(true, 0.05);
	g3.doAdj("算例数据/GPS网.txt", "平差结果/GPS网抗差估计结果.txt");
}