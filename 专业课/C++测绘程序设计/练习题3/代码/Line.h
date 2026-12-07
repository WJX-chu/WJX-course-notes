#include<string>
#include<Angle.h>
#include"Point.h"

class Line
{
public:
	Line() {};
	Line(Point& start, Point& end);                           // 两点设一边
	Line(double x1, double y1, double x2, double y2);         // 四坐标设一边
	void Set_Range_Name(string startp, string endp);          // 设置边名
	void ShowRange();           // 输出一条边的信息 
	Angle A0();                 // 计算边的坐标方位角 
	double Dist();              // 计算边的边长
private:
	Point Startp;              // 边的起点
	Point Endp;                // 边的终点
};

Line::Line(Point& st, Point& end)
{
	Startp.SetName(st.getName());
	Startp.SetData(st.getX(), st.getY());
	Endp.SetName(end.getName());
	Endp.SetData(end.getX(), end.getY());
}
Line::Line(double x1, double y1, double x2, double y2)
{
	Startp.SetName("");      // 或者设置默认名称
	Startp.SetData(x1, y1);
	Endp.SetName("");
	Endp.SetData(x2, y2);
}
double Line::Dist()
{
	double dx, dy, S;
	dx = Endp.X - Startp.X;
	dy = Endp.Y - Startp.Y;
	S = sqrt(dx * dx + dy * dy);
	return S;
}
Angle Line::A0()
{
	double dx, dy, S;
	dx = Endp.X - Startp.X;
	dy = Endp.Y - Startp.Y;
	S = Dist();
	if (S == 0) return 0;
	Angle A = acos(dx / S);
	if (dy < 0) A = 2 * 3.141592653589793 - A;
	return A;
}
void Line::ShowRange()
{
	ofstream ou("OUT.txt", ios::app);
	ou.precision(10);
	cout.precision(10);
	cout << "   起点：" << Startp.getName() << "  X=" << Startp.getX() << "  Y=" << Startp.getY() << endl;
	cout << "   终点：" << Endp.getName() << "  X=" << Endp.getX() << "  Y=" << Endp.getY() << endl;
	cout << "   边长：" << Dist() << "  坐标方位角：" << A0() << endl << endl;
	ou << "   起点：" << Startp.getName() << "  X=" << Startp.getX() << "  Y=" << Startp.getY() << endl;
	ou << "   终点：" << Endp.getName() << "  X=" << Endp.getX() << "  Y=" << Endp.getY() << endl;
	ou << "   边长：" << Dist() << "  坐标方位角：" << A0() << endl << endl;
	ou.close();
}
void Line::Set_Range_Name(string startp, string endp)
{
	Startp.SetName(startp);
	Endp.SetName(endp);
}