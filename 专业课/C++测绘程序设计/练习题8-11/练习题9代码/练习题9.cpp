#include "13.h"
void main()
{
    PlaneNet XY;
    XY.doAdj("算例数据/长大.txt", "计算结果/13长大_JD平差结果.txt");
    XY.setRobust(true,0.05);
    XY.doAdj("算例数据/WDXDX.txt", "计算结果/13WDXDX-KC05结果.txt");
}

#include "15.h"
void main()
{
    PlaneNet XY;
    XY.doAdj("算例数据/长大.txt", "计算结果/15长大_JD平差结果.txt");
    XY.setRobust(true, 0.05);
    XY.doAdj("算例数据/WDXDX.txt", "计算结果/15WDXDX-KC05结果.txt");
}