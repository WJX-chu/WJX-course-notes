#include <iostream>

#include "4.h"
int main()
{
	HeightNet HH;
	//第4题
	cout << "=======第4题=======" << endl;
	HH.setRobust(false);                                   // 最小二乘平差
	HH.doAdj("算例数据/水准网（测站数）.txt", "平差结果/4水准网(测站数)经典平差结果.txt");
	HH.setRobust(true, 0.01);                              // 抗差估计
	HH.doAdj("算例数据/水准网（测站数）.txt", "平差结果/4水准网(测站数)抗差估计结果0.01.txt");
}

//#include "5.h"
//int main()
//{
//	HeightNet HH;
//	//第5题
//	cout << "=======第5题=======" << endl;
//	// 需要计算近似高程
//	HH.setRobust(false);
//	HH.doAdj("算例数据/水准网（测站数）.txt", "平差结果/5水准网(测站数)经典平差结果.txt");
//	// 不计算近似高程，直接设为0
//	HH.setRobust(false);
//	HH.doAdjZero("算例数据/水准网（测站数）.txt", "平差结果/5水准网(测站数)近似高程为零.txt");
//}

//#include "HeightNet.h"
//int main()
//{
//	HeightNet HH;
//	//第7题
//	cout << "=======第7题=======" << endl;
//	// 附合水准路线（经典平差)
//	HH.setRobust(false);
//	HH.doAdj("算例数据/水准网（附合）.txt", "平差结果/7水准网(附合)平差结果.txt");
//	// 闭合水准路线（经典平差）
//	HH.setRobust(false);
//	HH.doAdj("算例数据/水准网（闭合）.txt", "平差结果/7水准网(闭合)平差结果.txt");
//}