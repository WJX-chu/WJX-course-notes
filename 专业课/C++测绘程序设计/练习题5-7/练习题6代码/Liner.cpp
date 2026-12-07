#include"Liner.h"

bool Liner:: fileread(string infilename)
{
   ifstream in(infilename,ios::_Nocreate);
   if(!in) return false;                      // 文件不存在
   in>>n;                                     // 由文件输入拟合计算点个数
   Pt=new Point[n];                           // 建立测量点动态数组
   for(int i=0;i<n;i++)
      in>>Pt[i].name>>Pt[i].x>>Pt[i].y;       // 输入测量点数据
   in.close();
   return true;
}
bool Liner::Cal()
{
    aa.setMatsRowsCols(n,2);                  // 设置平差相关矩阵阶数（s=0）
    aa.P.setUnitMat();                        // 权阵aa.P设为单位阵
    for(int i=0;i<n;i++)                      // 用测量点数据设置aa.A与aa.l
    {
       aa.A(i,0)=Pt[i].x;
       aa.A(i,1)=1;
       aa.l(i,0)=Pt[i].y;
    }
    if(!aa.doAdj()) return false;             // 若平差失败，推出程序
    a=aa.X(0,0); 
    b=aa.X(1,0);
    Dab=aa.DXX;
    return true; 
}
void Liner::Set_robust(bool true_false,double XC)
{
   aa.setRobust(true_false);                 // 打开或关闭抗差开关
   aa.setIteCdt(XC);                         // 设置迭代终止条件
}
bool Liner:: Resultsave(string outfilename)
{
   //1向文件输出
   ofstream ou(outfilename);
   ou.precision(7);
   if(!ou) return false;
     ou<<"  1、直线参数计算测量点个数："<<n<<endl;
     ou<<"  2、拟合点坐标数据："<<endl;
   for(int i=0;i<n;i++)
     ou<<"    "<<Pt[i].name<<"   "<<Pt[i].x<<"   "<<Pt[i].y<<endl;
   if(aa.getRobust())
     ou<<"  3、直线参数计算结果(抗差估计,"<<aa.getIteCdt()<<")："<<endl;
   else
     ou<<"  3、直线参数计算结果(经典平差)："<<endl;
     ou<< "    a="<<a<<endl;
     ou<< "    b="<<b<<endl;
     ou<<"  4、直线参数协方差矩阵："<<endl;
     ou<<Dab<<endl;
	 ou.close();
	//2向屏幕输出 
	 cout<<"  1、直线参数计算测量点个数："<<n<<endl;
     cout<<"  2、拟合点坐标数据："<<endl;
   for(int i=0;i<n;i++)
     cout<<"    "<<Pt[i].name<<"   "<<Pt[i].x<<"   "<<Pt[i].y<<endl;
   if(aa.getRobust())
     cout<<"  3、直线参数计算结果(抗差估计," << aa.getIteCdt() << ")："<<endl;
   else
     cout<<"  3、直线参数计算结果(经典平差)："<<endl;
     cout<< "    a="<<a<<endl;
     cout<< "    b="<<b<<endl;
     cout<<"  4、直线参数协方差矩阵："<<endl;
     cout<<Dab<<endl;
	 return true;
}