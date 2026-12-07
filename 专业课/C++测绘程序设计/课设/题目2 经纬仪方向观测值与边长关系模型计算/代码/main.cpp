#include "modfit.h"
#include <iostream>
using namespace std;

void main()
{
	ModFit a;
	a.setRobust(false);
	a.doAdj("算例数据/Leica_TS06plus.txt", "比较结果/Leica_TS06plus_result.txt");
	// Leica_TS06plus2是含有粗差的文件
	a.doAdj("算例数据/Leica_TS06plus2.txt", "比较结果/Leica_TS06plus2_result.txt");
	a.setRobust(true, 0.05);
	a.doAdj("算例数据/Leica_TS06plus2.txt", "比较结果/Leica_TS06plus2_抗差result.txt");
	a.doAdj("算例数据/Topcon.txt", "比较结果/Topcon_抗差result.txt");
}