#include <iostream>
#include <iomanip>
#include <fstream>
#include <cmath>
#include <string>
#include "Angle.h"
using namespace std;

class SJGC 
{
private:
    double D;      // 水平距离（米）
    Angle z1;  // 往测竖直角（度）
    Angle z2;  // 返测竖直角（度）
    double h_in1; // 往测仪器高（米）
    double h_tar1; // 往测目标高（米）
    double h_in2; // 返测仪器高（米）
    double h_tar2; // 返测目标高（米）
    double h1; // 往测高差
    double h2; // 返测高差
    double h_ave; // 平均高差
    double h_lim; // 高差限差

    // 计算往返测高差值
    double h12();
    
    // 进行往返测高差限差检验
    bool checkLimit();

public:
    // 构造函数
    SJGC();
    
    // 设置数据
    void setData(double dist, double z1, double z2, double in1, double tar1, double in2, double tar2);
    
    // 计算三角高程
    void calculateHeight();
    
    // 从文件读取数据
    bool readFile(ifstream& infile);
    
    // 将结果写入文件
    bool writeFile(ofstream& outfile);
};

// 构造函数
SJGC::SJGC() 
{
    D = 0.0;
    z1 = Angle(0.0);
    z2 = Angle(0.0);
    h_in1 = 0.0;
    h_tar1 = 0.0;
    h_in2 = 0.0;
    h_tar2 = 0.0;
    h1 = 0.0;
    h2 = 0.0;
    h_ave = 0.0;
    h_lim = 0.0;
}

// 设置数据
void SJGC::setData(double dist, double z1, double z2, double in1, double tar1, double in2, double tar2) 
{
    D = dist;
    this->z1.setAngleDegree(z1);
    this->z2.setAngleDegree(z2);
    h_in1 = in1;
    h_tar1 = tar1;
    h_in2 = in2;
    h_tar2 = tar2;
}

// 计算往返测高差差值
double SJGC::h12()
{
    double a = fabs(h1 + h2);
    double b;
    if (a <= 10e-6)
        b = 0;
    else
        b = a;
    return b;
}

// 进行往返测高差限差检验
bool SJGC::checkLimit()
{
    // 计算限差值（20√D mm，D以km为单位）
    h_lim = 20.0 * sqrt(D / 1000.0) / 1000.0;
    double difference = h12();
    return difference <= h_lim;
}

// 计算三角高程
void SJGC::calculateHeight()
{
    // 从Angle对象获取弧度值
    double rad1 = z1.getRadian();
    double rad2 = z2.getRadian();
    // 计算往测高差：h = D * tan(竖直角) + 仪器高 - 目标高
    h1 = D * tan(rad1) + h_in1 - h_tar1;
    // 计算返测高差
    h2 = D * tan(rad2) + h_in2 - h_tar2;
    // 计算平均高差
    h_ave = fabs((h1 - h2) / 2);
}

// 从文件读取数据
bool SJGC::readFile(ifstream& infile) 
{
    if (!infile)
    {
        return false;
    }
    
    double z1_val, z2_val;
    infile >> D >> z1_val >> z2_val >> h_in1 >> h_tar1 >> h_in2 >> h_tar2;
    if (!infile.fail()) 
    {
        z1.setAngleDegree(z1_val);
        z2.setAngleDegree(z2_val);
        return true;
    }
    return false;
}

// 将结果写入文件
bool SJGC::writeFile(ofstream& outfile) 
{
    if (!outfile)
    {
        cout << "无法打开输出文件" << endl;
        return false;
    }
    
    outfile << fixed << setprecision(2) << "水平距离: " << D  << " 米" << endl;
    outfile << fixed << setprecision(4) << "往测竖直角（度.分分秒秒）: " << z1.getAngleDegree() << endl;
    outfile << "返测竖直角（度.分分秒秒）: " << z2.getAngleDegree() << endl;
    outfile << fixed << setprecision(2)<< "往测仪器高: " << h_in1  << " 米" << endl;
    outfile << "往测目标高: " << h_tar1 << " 米" << endl;
    outfile << "返测仪器高: " << h_in2 << " 米" << endl;
    outfile << "返测目标高: " << h_tar2 << " 米" << endl;
    outfile << fixed << setprecision(4) << "往测高差: " << h1  << " 米" << endl;
    outfile << "返测高差: " << h2 << " 米" << endl;
    outfile << "往返测高差之差: " << h12() << " 米" << endl;
    outfile << "高差限差: " << h_lim << " 米" << endl;
    outfile << "限差检验结果: " << (checkLimit() ? "合格" : "不合格") << endl;
    outfile << "平均高差: " << h_ave << " 米" << endl;
    outfile << "-----------------------------------" << endl;
    
    return true;
}

int main() {
    SJGC th;
    ifstream infile("input.txt");
    ofstream outfile("output.txt");
    // 跳过第一行变量名说明
    string line;
    getline(infile, line);
    
    int count = 0;
    while (th.readFile(infile)) 
    {
        count++;
        outfile << "第 " << count << " 组数据" << endl;
        // 计算三角高程
        th.calculateHeight();
        // 将结果写入文件
        th.writeFile(outfile);
    }
    
    infile.close();
    outfile.close();
    cout << "共处理 " << count << " 组数据，结果已写入output.txt文件" << endl;
    
    return 0;
}