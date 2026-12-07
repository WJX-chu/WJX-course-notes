#pragma once                                    // 版本：VS2019（2023）
#include <iostream>                             // 输入/输出流
#include <fstream>                              // 文件流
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
	Mat(int hang,int lie);                      //初始化已知行列的矩阵
    Mat(const Mat &S);                          //拷贝构造函数
	Mat(int hl);                                //定义方阵  
	~Mat();                                     //析构函数	
	void setRows(int h);                        //设置矩阵行数   
	void setCols(int l);                        //设置矩阵列数 
	void setRowsCols(int h,int l);              //设置矩阵行、列数
	int  getRows();                             //返回矩阵行数   
	int  getCols();                             //返回矩阵列数   
    void getRowsCols(int &rows,int &cols);      //返回矩阵的行列数
	void setElem(int h,int l,double m);         //设置矩阵h、l位置元素的值
	double& getElem(int h, int l);              //返回矩阵h、l位置的元素
	void setALL();                              //键盘输入矩阵元素
	void setUnitMat();                          //设置矩阵为单位阵
    void set1();                                //设置矩阵所有元素为1
	void set0();                                //设置矩阵所有元素为0
	bool isUnitMat();							//判断矩阵是否为单位阵
	Mat & operator = (const Mat &other);        //矩阵对矩阵赋值	
	bool operator ==(Mat A);					//判断两个矩阵是否相等
    Mat & operator +=(Mat other);				//定义矩阵的和等于操作
	Mat operator + (Mat B);						//两个矩阵相加运算
	Mat operator - (Mat B);						//两个矩阵相减运算
    Mat operator * (Mat B);						//两个矩阵相乘运算
    friend Mat operator * (double A,Mat B);		//数乘矩阵运算
    Mat operator * (double B);                  //矩阵乘数运算
    Mat operator / (double B);                  //矩阵除以数运算
    friend ostream & operator <<(ostream &ou,Mat A);	//输出矩阵
    friend istream & operator >>(istream &in,Mat &A);	//输入矩阵
    double & operator () (int h,int l);					//返回h行l列位置的元素	
    bool isValid();								//判断矩阵是否有效(是否有数据)
	Mat inverse();								//计算方阵的逆阵（若失败，则返回0×0的矩阵）
 	Mat transpose();							//矩阵转置计算，返回转置矩阵
    int rank();									//计算矩阵的秩          
    double det();								//计算矩阵行列式的值   
	double trace();								//计算矩阵的迹
	Mat childMat(int row1,int rank1,int row2,int rank2);  
												//构造row1-row2~rank1-rank2的子矩阵
	Mat childMat(int rows,int cols);
												//构成(rows,cols)元素的子矩阵
    Mat delRow(int i);							//去掉第i行得到新矩阵
    Mat delCol(int i);							//去掉第i列得到新矩阵
	Mat delRowCol(int i,int j);					//去掉第i行和第j列得到新矩阵
	static double getCalPrecision();            //返回计算精度
  	static void setCalPrecision(double Pre=1E-12);    //设置矩阵计算精度
  private:										//私有成员声明 
  	int rows;									//矩阵的行数（访问时下标：0到row-1）
	int cols;									//矩阵的列数（访问时下标：0到rank-1）
    double *elems;								//矩阵元素（拉直一维动态数组）
	static double calPrecision;					//计算精度
	Mat inverse1();								//计算逆阵（直接变换,阶数>5时应用）
	void setRowsCols();							//用rows和cols的值设置矩阵阶数，并将元素赋值为0
	bool exRow(int,int);						//交换矩阵的两行元素
	bool exCol(int,int);						//交换矩阵的两列元素
};

/***********************************************************************************/
/***********************************************************************************/

/* 返回a保留t位小数的值，主要用于数据的输出位数控制，不改变a的值 */
double setFloat(double a, int t)
{                             
	double b = fabs(a);							// 计算a的绝对值 
	if (b < 0.5 * pow(10.0, -t)) 
		return 0;		                        // 若数据小于输出位数值
	b *= pow(10.0, t);							// 对b乘以10的t次方
	if (b - floor(b) >= 0.5) 
		b = floor(b) + 1;	                    // 若小数部分的值>=0.5
	else  
		b = floor(b);							// 对b的小数取整
	b /= pow(10.0, t);							// 对b除以10的t次方
	if (a < 0) 
		b = -b;                                 // 对a为负数的处理
	return b;									// 返回b的值
}

/* 矩阵默认的计算精度为1E-12 */
double Mat::calPrecision = 1E-12;

/* 判断矩阵是否有效(有数据) */
inline bool Mat::isValid()
{
	if (rows < 1 || cols < 1) 
		return false;		                    // 无效矩阵（无行列数）
	else 
		return true;							// 有效矩阵                      
}

/* 定义矩阵和等于操作 */
Mat& Mat:: operator +=(Mat other)
{
	*this = *this + other;						// 当前矩阵=当前矩阵+other矩阵
	return *this;								// 返回当前矩阵
}

/* 去掉第ii行构造新矩阵 */
Mat Mat::delRow(int ii)
{
	if (ii<0 || ii>rows - 1)
	{
		cout << "Mat::delRow(int ii)错误：给定的行数ii超出原矩阵阶数！" << endl;
		return Mat(0, 0);
	}
	Mat C(rows - 1, cols);                      // 新矩阵行数减1
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			if (i < ii) C(i, j) = (*this)(i, j);
			else if (i == ii) continue;         // 删除第ii行元素 
			else C(i - 1, j) = (*this)(i, j);
	return C;
}

/* 去掉第ii列构造新矩阵 */
Mat Mat::delCol(int ii)
{
	if (ii<0 || ii>cols - 1)
	{
		cout << "Mat::delCol(int ii)错误：给定列数ii超出原矩阵阶数！" << endl;
		return Mat(0, 0);
	}
	Mat C(rows, cols - 1);                      // 定义返回矩阵
	for (int i = 0; i < cols; i++)
		for (int j = 0; j < rows; j++)
			if (i < ii) 
				C(j, i) = (*this)(j, i);        // 返回矩阵赋值
			else if (i == ii) 
				continue;                       // 删除第ii列元素                      
			else 
				C(j, i - 1) = (*this)(j, i);    // 返回矩阵赋值
	return C;									// 返回结果矩阵
}

/* 去掉第i行、第j列构造新矩阵 */
Mat Mat::delRowCol(int i, int j)
{
	Mat C = delRow(i);							// 删除第i行元素，形成返回矩阵C                     
	return C.delCol(j);							// 删除C第j列元素，返回C
}

/* 矩阵插入符重载定义（矩阵流输出） */
ostream& operator<<(ostream& ou, Mat A)
{
	for (int i = 0; i < A.rows; i++)            // 行循环
	{
		ou << "     ";							// 先输出空格
		for (int j = 0; j < A.cols; j++)		// 列循环
			ou << " " << A(i, j);				// 输出该元素
		ou << endl;								// 转到下一行  
	}
	return ou;									// 返回输出流对象
}

/* 矩阵提取符 */
istream& operator >>(istream& in, Mat& A)
{
	for (int i = 0; i < A.rows; i++)
		for (int j = 0; j < A.cols; j++)
			in >> A(i, j);                      // 输入矩阵元素
	return in;									// 返回输入流
}

/* 构造未知阶数的矩阵 */
Mat::Mat()
{
	rows = cols = 0;							// 行列数均设置为0
	elems = new double;							// 定义为动态变量
	*elems = 0;									// 该变量赋值为0
}

/* 析构函数 */
Mat::~Mat()
{
	if (rows + cols > 1)  
		delete[] elems;                         // 释放矩阵元素动态数组   
	else 
		delete elems;                           // 释放动态变量
	elems = NULL;
}

/* 两矩阵是否相等的判断 */
bool Mat::operator==(Mat A)
{
	if (rows != A.rows || cols != A.cols)
		return false;							// 行列数不相等则矩阵不相等
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			if (fabs(getElem(i, j) - A(i, j)) > calPrecision)
				return false;					// 若有元素不相等则矩阵不相等
	return true;                                // 两矩阵相等
}

/* 返回矩阵行数 */
int Mat::getRows()   
{
	return rows;								// 返回当前矩阵行数
}

/* 返回矩阵列数 */
int Mat::getCols()
{
	return cols;								// 返回当前矩阵列数
}

/* 返回矩阵行、列数 */
void Mat::getRowsCols(int& rows, int& cols)
{
	rows = this->rows;							// 当前矩阵行数
	cols = this->cols;							// 当前矩阵列数
}

/* 计算矩阵的迹 */
double Mat::trace()
{
	if (rows != cols) 
		return UNK;				                // 非方阵不计算其迹
	double S = 0;								// 定义返回数据
	for (int i = 0; i < rows; i++)
		S += getElem(i, i);						// 计算对角线元素之和
	return S;									// 返回S
}

/* 设置矩阵阶数 */
void Mat::setRowsCols()
{
	delete[]elems; 
	elems = NULL;				                // 释放元素动态数组
	elems = new double[rows * cols];			// 新开辟内存空间
	set0();										// 新矩阵元素全部设为零
}

/* 设置矩阵行数 */
void Mat::setRows(int h)
{
	rows = h;									// 行数赋值
	setRowsCols();								// 重新分配内存空间
}

/* 设置矩阵列数 */
void Mat::setCols(int l)
{
	cols = l;									// 列数赋值
	setRowsCols();								// 重新分配内存空间
}

/* 设置矩阵行、列数 */
void Mat::setRowsCols(int rows, int cols)
{
	this->rows = rows;
	this->cols = cols;							// 设置行、列数
	setRowsCols();                              // 分配内存空间
}

/* 结点类（在矩阵逆阵计算函数inverse1()中使用） */
class node { 
public:
	int dat1;                                   // 定义结点数据1 
	int dat2;                                   // 定义结点数据2
	node(int d1 = 0, int d2 = 0);
};
/* node类成员函数定义 */
node::node(int d1, int d2)
{
	dat1 = d1;
	dat2 = d2;
}

/* 栈类（在矩阵逆阵计算函数inverse1()中使用） */
class stack {
public:
	node* SZ;									// 定义栈顶结点指针                               
	stack() { i = 0; SZ = new node[1]; }
	~stack() { delete[]SZ; SZ = NULL; }
	void push(int, int);						// 定义压入函数
	node pop();									// 定义弹出函数
	int i;
};
/* 入栈 */
void stack::push(int t1, int t2)				// 压入一个结点进栈 
{
	node New_node(t1, t2);						// 定义新结点
	node* LS = new node[i];
	for (int j = 0; j < i; j++)
		LS[j] = SZ[j];
	delete[]SZ;									// 删除原结点数组
	SZ = NULL;
	SZ = new node[i + 1];						// 定义新结点数组
	for (int j = 0; j < i; j++)
		SZ[j] = LS[j];							// 保存原结点数组
	delete[]LS;
	LS = NULL;
	SZ[i] = New_node;							// 插入新结点
	i++;
}
/* 弹出栈（用于inverse1()） */
node stack::pop()
{
	if (i)
	{
		i--;
		return SZ[i];
	}
	return node(0, 0);
}

/* 返回矩阵h行、l列元素 */
double& Mat::getElem(int h, int l)
{
	if (h<0 || h>rows - 1 || l<0 || l>cols - 1)
	{
		cout << " Mat::getElem(int h, int l)错误: 矩阵行列数超限！" << endl;
		exit(1);
	}
	return elems[l + h * cols];					// 返回第l行和h列元素(起始行列数均为0) 
}

/* 返回矩阵h行、l列元素 */
double& Mat:: operator () (int h, int l)
{
	return getElem(h, l);						// 返回第l行和h列的元素(起始行列数为0)}
}
/* 设置矩阵元素 */
void Mat::setElem(int h, int l, double m)
{
	getElem(h, l) = m;							// h、l对应位置元素赋值
}

/* 键盘输入矩阵所有元素 */
void Mat::setALL()
{
	cout << "请输入(" << rows << "×" << cols << ")矩阵的元素:" << endl;
	for (int i = 0; i < rows * cols; i++)
		cin >> elems[i];						// 从屏幕逐一输入矩阵元素
}

/* 判断矩阵是否为单位阵 */
bool Mat::isUnitMat()
{
	if (rows != cols || !isValid()) 
		return false;	                        // 矩阵无效或非方阵则非单位阵
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			if (i == j && fabs(getElem(i, j) - 1) > calPrecision ||
				i != j && fabs(getElem(i, j)) > calPrecision)   // 元素判断
				return false;
	return true;
}

/* 矩阵对矩阵赋值 */
Mat& Mat::operator = (const Mat& other)
{
	//1 检查是否是矩阵自赋值操作（如：A=A）
	if (this == &other)
		return *this;
	//2 释放原有的内存资源
	if (rows + cols > 1) 
		delete[] elems;		                    // 释放矩阵元素动态数组
	else 
		delete elems;							// 释放原内存空间
	elems = NULL;
	rows = other.rows;
	cols = other.cols;
	//3 分配新的内存资源，并复制数据
	elems = new double[rows * cols];
	for (int i = 0; i < rows * cols; i++)
		elems[i] = other.elems[i];              // 对应元素赋值		
   //4 返回当前矩阵
	return *this;
}

/* 设置矩阵所有元素为1 */
void Mat::set1()
{
	for (int i = 0; i < rows * cols; i++)
		elems[i] = 1;							// 所有元素值均设置为1              
}

/* 设置矩阵所有元素为0 */
void Mat::set0()
{
	for (int i = 0; i < rows * cols; i++)
		elems[i] = 0;
}

/* 设置矩阵为单位阵 */
void Mat::setUnitMat()
{
	if (rows != cols)							// 非方阵不操作
	{
		cout << "Mat::setUnitMat()错误：当前矩阵非方阵！" << endl;
		return;
	}
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			if (i == j) 
				setElem(i, j, 1);		        // 对角线元素设为1
			else 
				setElem(i, j, 0);				// 非对角线元素设为0
}

/* 拷贝初始化构造函数 */
Mat::Mat(const Mat& S)
{
	rows = S.rows;
	cols = S.cols;								// 阶数相等赋值
	elems = new double[rows * cols];            // 开辟新内存空间
	for (int i = 0; i < rows * cols; i++)
		elems[i] = S.elems[i];					// 矩阵元素赋值
}

/* 构造确定行列数的矩阵 */
Mat::Mat(int hang, int lie)
{
	rows = hang;
	cols = lie;                                 // 确定阶数
	elems = new double[hang * lie];				// 定义元素动态数组
	set0();                                     // 矩阵元素赋值为0
}

/* 可用于定义方阵的构造函数 */
Mat::Mat(int hl)
{
	elems = new double[hl * hl];				// 分配内存空间 
	setRowsCols(hl, hl);						// 设置行列数
}

/* 交换矩阵的两行元素 */
bool Mat::exRow(int row1, int row2)
{
	if (row1<0 || row1>rows - 1 || row2<0 || row2>rows - 1)
	{
		cout << "Mat::exRow(int row1,int row2) 错误::交换行数超限！" << endl;
		return false;
	}
	if (row1 == row2) 
		return true;
	for (int i = 0; i < cols; i++)
	{
		double ex = getElem(row1, i);
		setElem(row1, i, getElem(row2, i));
		setElem(row2, i, ex);
	}
	return true;
}

/* 交换矩阵的两列元素 */
bool Mat::exCol(int col1, int col2)
{
	if (col1<0 || col1>cols - 1 || col2<0 || col2>cols - 1)
	{
		cout << "Mat::exCol() 错误::交换列数超限！" << endl;
		exit(1);
	}
	if (col1 == col2) 
		return true;
	for (int i = 0; i < rows; i++)
	{
		double ex = getElem(i, col1);
		setElem(i, col1, getElem(i, col2));
		setElem(i, col2, ex);
	}
	return true;
}

/* 矩阵转置，返回值为转置后矩阵 */
Mat Mat::transpose()
{
	Mat C(cols, rows);							// 构造转置结果矩阵
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			C(j, i) = getElem(i, j);			// 设置转置矩阵的值
	return C;									// 返回转置矩阵
}

/* 矩阵求和，返回和矩阵 */
Mat Mat::operator + (Mat B)
{
	if (rows != B.rows || cols != B.cols)
	{
		cout << "Mat::矩阵相加计算错误：两矩阵阶数不同!" << endl;
		return Mat(0, 0);
	}
	Mat C(rows, cols);							// 定义计算结果矩阵
	for (int i = 0; i < rows * cols; i++)
		C.elems[i] = this->elems[i] + B.elems[i];   // 矩阵对应元素求和
	return C;									// 返回结果矩阵
}

/* 计算两矩阵的差，返回差矩阵 */
Mat Mat::operator - (Mat B)
{
	if (rows != B.rows || cols != B.cols)
	{
		cout << "Mat::矩阵相减计算错误：两矩阵阶数不同!" << endl;
		return Mat(0, 0);
	}
	Mat C(rows, cols);							// 定义计算结果矩阵
	for (int i = 0; i < rows * cols; i++)
		C.elems[i] = this->elems[i] - B.elems[i];    // 对应元素求差
	return C;									// 返回计算结果
}

/* 矩阵相乘计算，返回乘积矩阵 */
Mat Mat::operator * (Mat B)
{
	if (this->cols != B.rows)
	{
		cout << "Mat::矩阵乘积计算错误:矩阵阶数不满足相乘条件! " << endl;
		return Mat(0, 0);
	}
	int Crow = this->rows;
	int Crank = B.cols;
	int Brow = B.rows;
	Mat C(Crow, Crank);							// 定义计算结果矩阵
	for (int i = 0; i < Crow; i++)              // 计算乘积矩阵元素
		for (int j = 0; j < Crank; j++)
			for (int k = 0; k < Brow; k++)
				C(i, j) += this->getElem(i, k) * B(k, j);   
    return C;									// 返回结果矩阵
}

/* 数乘矩阵计算，返回结果矩阵 */
Mat operator * (double A, Mat B)
{
	int Crow = B.rows;
	int Crank = B.cols;
	Mat C(Crow, Crank);
	for (int i = 0; i < (Crow * Crank); i++)
		C.elems[i] = A * B.elems[i];
	return C;
}

/* 矩阵乘数计算，返回结果矩阵 */
Mat Mat::operator * (double B)
{
	Mat A(rows, cols);
	A = B * (*this);
	return A;
}

/* 矩阵除以数计算，返回结果矩阵 */
Mat Mat::operator / (double B)
{
	if (B == 0)
	{
		cout << "Mat::矩阵除以数错误 :除数为0！" << endl;
		return Mat(0, 0);
	}
	Mat C(rows, cols);
	for (int i = 0; i < (rows * cols); i++)
		C.elems[i] = this->elems[i] / B;
	return C;
}

/* 行列变换矩阵求逆计算，返回逆阵 */
Mat Mat::inverse()
{
	if (rows != cols || rows == 0)              // 判断矩阵是否方阵
	{
		cout << " Mat::inverse() 错误: 求逆矩阵不是方阵！ " << endl;
		return Mat(0, 0);						// 不可求逆，返回0阵
	}
	if (rows >= 5)
		return inverse1();						// 如果矩阵阶数大，采用矩阵直接变换法计算
	Mat C(rows, rows);
	C.setUnitMat();								// 定义单位阵
	Mat A = *this;								// 定义变换矩阵
	double MAXX, b;
	int h, m, i, j, k;
	m = rows;
	for (i = 0; i < m; i++)
	{
		MAXX = 0;  h = 0;
		if (fabs(A(i, i)) < 1E-5 && i < m - 1)	// 对矩阵主元为零或太小的处理
		{
			for (int l = i + 1; l < m; l++)
				if (fabs(A(l, i)) > MAXX)
				{
					MAXX = fabs(A(l, i));
					h = l;						// 找到主元对应列最大元素行数
				}
			if (h != i)
				for (int k1 = 0; k1 < m; k1++)
				{
					A(i, k1) += A(h, k1);
					C(i, k1) += C(h, k1);
				}
		}
		if (fabs(A(i, i)) < calPrecision)		// 若主元为零
		{
			cout << " Mat::inverse()错误: 求逆矩阵不满秩 ! " << endl;
			return Mat(0, 0);					// 不可求逆，返回0阵
		}
		b = A(i, i);
		for (j = 0; j < m; j++)                 // 矩阵行变换法求逆
		{
			A(i, j) /= b;
			C(i, j) /= b;
		}
		for (j = 0; j < m; j++)
		{
			b = A(j, i);
			for (k = 0; k < m; k++)
				if (i != j)
				{
					A(j, k) -= b * A(i, k);
					C(j, k) -= b * C(i, k);
				}
		}
	}
	return C;
}

/* 矩阵直接变换法求逆，计算速度较快 */
Mat Mat::inverse1()
{
	Mat C = *this;                              // 定义求逆结果矩阵
	stack exRow;
	for (int i = 0; i < rows; i++)
	{
		int h = i;
		double b = fabs(C(i, i));
		if (i < rows - 1)
		{
			for (int j = i; j < rows; j++)
				if (fabs(C(j, i)) > b)
				{
					h = j;
					b = fabs(C(j, i));
				}
			if (h != i)
			{
				C.exRow(h, i);
				exRow.push(h, i);
			}
		}
		if (fabs(C(i, i)) < calPrecision)
		{
			cout << "Mat::inverse1()错误: 求逆矩阵不满秩 !  \n";
			return Mat(0, 0);					// 不可求逆，返回0阵
		}
		double a = 1 / C(i, i);
		C(i, i) = a;
		for (int j = 0; j < rows; j++)
			if (j != i)
				C(j, i) = -a * C(j, i);
		for (int j = 0; j < rows; j++)
			for (int k = 0; k < rows; k++)
				if (i != k && j != i)
					C(j, k) = C(j, k) + C(j, i) * C(i, k);
		for (int j = 0; j < rows; j++)
			if (j != i)
				C(i, j) = a * C(i, j);
	}
	while (exRow.i)
	{
		node p = exRow.pop();
		C.exCol(p.dat1, p.dat2);
	};
	return C;
}

/* 计算矩阵的秩，返回秩的值
   方法：将矩阵通过行变换变为对角线形式，然后计算对角线元素非零个数 */
int Mat::rank()
{
	Mat C;
	if (rows < cols)                            // 若行数小于列数
		C = this->transpose();                  // 用转置矩阵计算   
	else C = *this;
	int rows = C.rows;
	int cols = C.cols;
	double b, js(0);
	int h, Z(cols), i, j, k;
	for (i = 0; i < cols; i++)
	{
		h = i;
		b = fabs(C(i, i));
		if (b < 1E-5)                           // 对主元为零或很小的处理
			for (int l = i + 1; l < rows; l++)
				if (fabs(C(l, i)) > b)
				{
					h = l;
					b = fabs(C(l, i));
				}
		if (h != i) C.exRow(h, i);
		if (fabs(C(i, i)) < calPrecision)
		{
			
			Z--;
			continue;
		}
		for (j = i + 1; j < rows; j++)
		{
			b = C(j, i) / C(i, i);
			for (k = 0; k < cols; k++)
				C(j, k) -= b * C(i, k);			// 矩阵行变换
		}
	}
	return Z;
}

/* 计算矩阵行列式，返回行列式的值
   方法：将矩阵通过行变换变为对角线形式，然后计算对角线元素的乘积 */
double Mat::det()
{
	if (rows != cols)
	{
		cout << "行列式计算函数Mat::det(Mat &A)错误：计算矩阵非方阵！" << endl;
		return UNK;
	}
	Mat C = (*this);
	double b;
	int i, j, k;
	for (i = 0; i < rows; i++)
		for (j = i + 1; j < rows; j++)
		{
			if (fabs(C(i, i)) < 1E-5)			// 对主元为零的处理：
				for (int l = i + 1; l < rows; l++)    
					                            // 主元为零时，将本列主元下
					if (C(l, i) != 0)			// 非零元素对应行加于主元行
					{
						for (int k1 = 0; k1 < cols; k1++)
							C(i, k1) += C(l, k1);
						break;
					}
			if (fabs(C(i, i)) < calPrecision)	// 处理后主元仍为零
				return 0;						// 则行列式值为零			  
			b = C.getElem(j, i) / C(i, i);		// 计算j行对主元的倍数
			for (k = 0; k < cols; k++)
				if (i != j)
					C(j, k) -= b * C(i, k);		// 列数据非主元位置变为零
		}
	b = 1.0;
	for (i = 0; i < rows; i++) 
		b *= C(i, i);	                        // 计算对角线元素乘积
	return b;
}

/* 用(row1,col1)~(row2,col2)元素构成新矩阵 */
Mat Mat::childMat(int row1, int rank1, int row2, int rank2)
{
	if (row1<0 || row1>rows - 1 || row2<0 || row2>rows - 1 ||
		rank1<0 || rank1>cols - 1 || rank2<0 || rank2>cols - 1)
	{
		cout << "Mat::childMat() 错误 : 选取起行列数超限！ " << endl;
		return Mat(0, 0);
	}
	if (row1 > row2 || rank1 > rank2)
	{
		cout << "Mat::childMat() 错误 : 起始行列数>终止行列数！" << endl;
		return Mat(0, 0);
	}
	int rows;
	rows = row2 - row1 + 1;
	int cols;
	cols = rank2 - rank1 + 1;
	Mat C(rows, cols);
	for (int i = row1; i < rows + row1; i++)
		for (int j = rank1; j < cols + rank1; j++)
			C.setElem(i - row1, j - rank1, getElem(i, j));
	return C;
}

/* 构成(rows,cols)元素的子矩阵 */
Mat Mat::childMat(int rows, int cols)
{
	Mat B = *this;
	if (rows<0 || rows>B.rows || cols<0 || cols>B.cols)
	{
		cout << "Mat::childMat(int rows,int cols)错误：行列数超限！" << endl;
		return Mat(0, 0);
	}
	Mat C(rows, cols);
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			C.setElem(i, j, B(i, j));
	return C;
}

/* 返回计算精度 */
double Mat::getCalPrecision()
{
	return calPrecision;
}

/* 设置计算精度 */
void Mat::setCalPrecision(double precision)
{
	calPrecision = precision;
}
/***********************************************************************************/