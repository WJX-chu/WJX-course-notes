#include "Coordinate3DTransfor.h"
#include "Coordinate3DTransforApprox.h"

int main()
{
	cout.precision(11);
	Coordinate3DTransfor A;
	A.transfor3DCoordinate("算例数据/大转角.txt", "计算结果/大转角_result_JD.txt");
	A.transfor3DCoordinate("算例数据/小转角.txt", "计算结果/小转角_result.txt");

	Coordinate3DTransforApprox B;
	B.transfor3DCoordinateApprox("算例数据/大转角.txt", "计算结果/11大转角_result_JD.txt");
	B.transfor3DCoordinateApprox("算例数据/小转角.txt", "计算结果/11小转角_result.txt");
	return 0;
}