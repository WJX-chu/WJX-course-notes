#pragma once
#include <iostream>
#include <cmath>
using namespace std;
class score
{
private:
	int n;
	int* scores;
public:
	void input();
	void cal();
	~score();
};

void score::input()
{
	cout << "成绩个数:";
	cin >> n;
	scores = new int[n];
	for (int i = 0; i < n; i++)
	{
		cout << "输入第" << i + 1 << "个学生的成绩:";
		cin >> scores[i];
	}
}

void score::cal()
{
	double sum1 = 0;
	for (int i = 0; i < n; i++)
		sum1 += scores[i];
	double avg = sum1 / n;
	double sum2 = 0;
	for (int i = 0; i < n; i++)
		sum2 += pow(avg - scores[i], 2);
	double m0 = sqrt(sum2 / n);
	cout << "平均分:" << avg << endl;
	cout << "中误差:" << m0 << endl;
}

score::~score()
{
	delete[]scores;
}