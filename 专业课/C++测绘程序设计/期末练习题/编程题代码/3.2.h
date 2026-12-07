#pragma once
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
void numSave(string filename)
{
	int n;
	cout << "数字个数:";
	cin >> n;
	double* A = new double[n];
	ofstream ou(filename);
	for (int i = 0; i < n; i++)
	{
		cout << "输入第" << i + 1 << "个数字:";
		cin >> A[i];
		ou << A[i] << endl;
	}
	ou.close();
	delete[]A;
}