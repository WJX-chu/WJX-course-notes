#include "CurveCalculate.h"

int main()
{
	CurveCalculate a;
	a.doCal("算例数据/圆曲线.txt", "计算结果/圆曲线_result.txt"); // 圆曲线
	a.doCal("算例数据/缓和曲线.txt", "计算结果/缓和曲线_result.txt"); // 缓和曲线
	return 0;
}