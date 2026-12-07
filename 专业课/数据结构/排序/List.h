#pragma once
#include <iostream>  
#include "ListNode.h"
using namespace std;

template<typename T> class List
{
private:
	int _size; 
	ListNodePosi(T) header;//头哨兵
	ListNodePosi(T) trailer;//尾哨兵

public:
	void init()//列表初始化
	{
		header = new ListNode<T>;
		trailer = new ListNode<T>;
		header->succ = trailer;
		header->pred = NULL;
		trailer->succ = NULL;
		trailer->pred = header;
	};

	int clear()//清空列表
	{
		int oldSize = _size;
		while (0 < _size)
			remove(header->succ);
		return oldSize;
	};

	void insertionSort(ListNode<T>* p, int n)//插入排序
	{
		for (int r = 0; r < n; r++)
		{
			insertA(search(p->data, r, p), p->data);
			p = p->succ;
			remove(p->pred);
		};
	};

	void print()
	{
		for (ListNode<T>* p = header->succ; p != trailer; p = p->succ)
			cout<<p->data<<" ";
		cout << endl;
	};

	List()
	{
		init();
	};

	~List()
	{
		clear();
		delete header;
		delete trailer;
	};

	T& operator[](int r) const//重载
	{
		ListNode<T>* p = first();
		while (0 < r--)
			p = p->succ;
		return p->data;
	};

	T remove(ListNode<T>* p) //删除
	{
		T e = p->data;
		p->pred->succ = p->succ;
		p->succ->pred = p->pred;
		delete p;
		_size--;
		return e;
	};

	ListNode<T>* search(T const& e, int n, ListNode<T>* p)const//查找
	{
		while (0 <= n--)
			if (((p = p->pred)->data) <= e)
				break;
		return p;
	};
	
	ListNode<T>* insertA(ListNode<T>* p, T const& e)//e当作p后继插入
	{
		_size++;
		return p->insertAsSucc(e);
	};

	ListNode<T>* insertB(ListNode<T>* p, T const& e)//e当作p前驱插入
	{
		_size++;
		return p->insertAsPred(e);
	};

	ListNode<T>* insertAsFirst(T const& e)//e当作首节点插入
	{
		_size++;
		return header->insertAsSucc(e);
	};

	ListNode<T>* insertAsLast(T const& e)//e当作末节点插入
	{
		_size++;
		return trailer->insertAsPred(e);
	};

	ListNode<T>* first()const//首节点位置
	{
		return header->succ;
	};

	ListNode<T>* last()const//末节点位置
	{
		return trailer->pred;
	};

};

