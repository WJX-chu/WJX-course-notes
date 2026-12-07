#include <iostream>
#include "RandArrGenerator.h"
#include "List.h"//列表
#include "Vector.h"//向量
#define quantity 10 //需要排序的数的数量
#define lo 0 //需要排序的数的最小值
#define hi 100 //需要排序的数的最大值
using namespace std;

int main()
{
	//随机数组生成
	RandArrGenerator rng(lo, hi, quantity);
	int myArr[quantity] = { 0 };
	rng.genRandomArray(myArr);
	cout << "排序前：";
	for (int j = 0; j < quantity; j++)
		cout << myArr[j] << " ";
	cout << endl;

	//用已有数组构造向量
	Vector<int> myVector(myArr, quantity);
	//排序
	myVector.mergeSort(0, quantity);
	//输出
	cout << "二路归并排序：";
	for (size_t i = 0; i < quantity; i++)
		cout << myVector._elem[i] << " ";
	cout << endl;

	//用已有数组构造列表
	List<int> myList;
	//排序
	for (size_t i = 0; i < quantity; i++)
		myList.insertAsLast(myArr[i]);

	myList.insertionSort(myList.first(), 10); 
	//输出
	cout << "插入排序：";
	myList.print();
};
