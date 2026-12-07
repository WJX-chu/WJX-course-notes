#pragma once

// 点类 - 表示平面上的测量点
class CPoint2D
{
private:
    string name;      // 点名
    double x;         // x坐标
    double y;         // y坐标
public:
    CPoint2D() : name(""), x(0), y(0) {}    // 构造函数
    CPoint2D(string n, double cx, double cy) : name(n), x(cx), y(cy) {}
    void setName(string n) { name = n; }    // 点名
    void setX(double cx) { x = cx; }        // x坐标
    void setY(double cy) { y = cy; }        // y坐标
    void setPoint(string n, double cx, double cy) { name = n; x = cx; y = cy; }
    string getName() const { return name; } // 点名获取
    double getX() const { return x; }       // x坐标获取
    double getY() const { return y; }       // y坐标获取
    void disp() const { cout << name << "   " << x << "   " << y << endl; } // 输出
};