#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T> struct Node
{
	T data;
	Node* next;
	Node(T val) :data(val), next(nullptr) {}
};

template <typename T> class Stack
{
private:
	Node<T>* top;

public:
	Stack() :top(nullptr) {}
	~Stack()
	{
		while (!isEmpty())
		{
			pop();
		}

	}

	bool isEmpty() const
	{
		return top == nullptr;
	}

	void push(const T& val)
	{
		Node<T>* newNode = new Node<T>(val);
		newNode->next = top;
		top = newNode;
	}

	T pop()
	{
		if (isEmpty())
		{
			throw out_of_range("Stack<>::pop():empty stack");
		}
		Node<T>* temp = top;
		T retVal = top->data;
		top = top->next;
		delete temp;
		return retVal;
	}

	int size() const
	{
		int sz = 0;
		Node<T>* current = top;
		while (current != nullptr)
		{
			++sz;
			current = current->next;
		}
		return sz;
	}

	int find(const T& q) const
	{
		Node<T>* current = top;
		int index = 0;
		while (current != nullptr)
		{
			if (current->data == q)
			{
				return index;
			}
			current = current->next;
			index++;
		}
		return -1;
	}

	Stack(const Stack& other) : top(nullptr) {
		Stack temp;
		Node<T>* curr = other.top;
		while(curr != nullptr) {
			temp.push(curr->data);
			curr = curr->next;
		}
		while(!temp.isEmpty()) {
			push(temp.pop());
		}
	}

	Stack& operator=(const Stack& other) {
		if(this != &other) {
			// 清空当前栈
			while(!isEmpty()) {
				pop();
			}
			
			// 复制其他栈的内容
			Stack temp;
			Node<T>* curr = other.top;
			while(curr != nullptr) {
				temp.push(curr->data);
				curr = curr->next;
			}
			while(!temp.isEmpty()) {
				push(temp.pop());
			}
		}
		return *this;
	}
};

