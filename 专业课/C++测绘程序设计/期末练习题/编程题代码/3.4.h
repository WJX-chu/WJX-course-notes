#pragma once
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;
void cal()
{
	ifstream in("3.4data.txt");
	int n;
	in >> n;//输入测量值个数
	double* A = new double[n];
	double sum1 = 0, sum2 = 0;
	for (int i = 0; i < n; i++)
	{
		in >> A[i];
		sum1 += A[i];
	}
	in.close();

	double avg = sum1 / n;//平均值
	for (int i = 0; i < n; i++)
		sum2 += pow(A[i] - avg, 2);
	delete[]A;
	double m0 = sqrt(sum2 / (n - 1));//中误差
	double m0avg = m0 / sqrt(n);//平均值中误差

	ofstream ou("3.4datares.txt");
	ou << "平均值:" << avg << endl;
	ou << "中误差:" << m0 << endl;
	ou << "平均值中误差:" << m0avg << endl;
	ou.close();
}