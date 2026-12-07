#pragma once                                    // 版本：VS2019（2023）
#include<iostream>                              // 输入/输出流
#include<fstream>                               // 文件流
#include <math.h>
using namespace std;
#if !defined PI                                 // 若无PI定义
#define PI (3.14159265358979312)                // 定义PI为圆周率π
#endif                                          // 结束关于PI的if
#if !defined RHO                                // 若无RHO定义
#define RHO (180.0/PI*3600)                     // 定义1弧度的秒值
#endif                                          // 结束关于RHO的if
#if !defined UNK                                // 若无UNK定义
#define UNK (-PI*PI*PI/RHO)                     // 定义UNK
#endif                                          // 结束关于UNK的if

double setFloat(double a, int t);               // 返回a保留t位小数的值

/* Mat类定义 */
class Mat
{                                // 定义矩阵的数据结构及其相关运算功能
public:                                       //公有成员声明
	Mat();                                      //初始化未知行列的矩阵	
	Mat(int hang, int lie);                      //初始化已知行列的矩阵
	Mat(const Mat& S);                          //拷贝构造函数
	Mat(int hl);                                //定义方阵  
	~Mat();                                     //析构函数	
	void setRows(int h);                        //设置矩阵行数   
	void setCols(int l);                        //设置矩阵列数 
	void setRowsCols(int h, int l);              //设置矩阵行、列数
	int  getRows();                             //返回矩阵行数   
	int  getCols();                             //返回矩阵列数   
	void getRowsCols(int& rows, int& cols);      //返回矩阵的行列数
	void setElem(int h, int l, double m);         //设置矩阵h、l位置元素的值
	double& getElem(int h, int l);              //返回矩阵h、l位置的元素
	void setALL();                              //键盘输入矩阵元素
	void setUnitMat();                          //设置矩阵为单位阵
	void set1();                                //设置矩阵所有元素为1
	void set0();                                //设置矩阵所有元素为0
	bool isUnitMat();							//判断矩阵是否为单位阵
	Mat& operator = (const Mat& other);        //矩阵对矩阵赋值	
	bool operator ==(Mat A);					//判断两个矩阵是否相等
	Mat& operator +=(Mat other);				//定义矩阵的和等于操作
	Mat operator + (Mat B);						//两个矩阵相加运算
	Mat operator - (Mat B);						//两个矩阵相减运算
	Mat operator * (Mat B);						//两个矩阵相乘运算
	friend Mat operator * (double A, Mat B);		//数乘矩阵运算
	Mat operator * (double B);                  //矩阵乘数运算
	Mat operator / (double B);                  //矩阵除以数运算
	friend ostream& operator <<(ostream& ou, Mat A);	//输出矩阵
	friend istream& operator >>(istream& in, Mat& A);	//输入矩阵
	double& operator () (int h, int l);					//返回h行l列位置的元素	
	bool isValid();								//判断矩阵是否有效(是否有数据)
	Mat inverse();								//计算方阵的逆阵（若失败，则返回0×0的矩阵）
	Mat transpose();							//矩阵转置计算，返回转置矩阵
	int rank();									//计算矩阵的秩          
	double det();								//计算矩阵行列式的值   
	double trace();								//计算矩阵的迹
	Mat childMat(int row1, int rank1, int row2, int rank2);
	//构造row1-row2~rank1-rank2的子矩阵
	Mat childMat(int rows, int cols);
	//构成(rows,cols)元素的子矩阵
	Mat delRow(int i);							//去掉第i行得到新矩阵
	Mat delCol(int i);							//去掉第i列得到新矩阵
	Mat delRowCol(int i, int j);					//去掉第i行和第j列得到新矩阵
	static double getCalPrecision();            //返回计算精度
	static void setCalPrecision(double Pre = 1E-12);    //设置矩阵计算精度

	bool isInvertible();    // 判断矩阵是否可逆

private:										//私有成员声明 
	int rows;									//矩阵的行数（访问时下标：0到row-1）
	int cols;									//矩阵的列数（访问时下标：0到rank-1）
	double* elems;								//矩阵元素（拉直一维动态数组）
	static double calPrecision;					//计算精度
	Mat inverse1();								//计算逆阵（直接变换,阶数>5时应用）
	void setRowsCols();							//用rows和cols的值设置矩阵阶数，并将元素赋值为0
	bool exRow(int, int);						//交换矩阵的两行元素
	bool exCol(int, int);						//交换矩阵的两列元素
};