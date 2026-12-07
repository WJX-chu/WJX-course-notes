#pragma once
#include"Vector.h"
#include"Stack.h"

class Queen
{
public:
	int x;
	int y;
public:
	Queen(int xx = 0, int yy = 0) :x(xx), y(yy) {};
	bool operator==(Queen const& q)const
	{
		return(x == q.x) || (y == q.y) || (x + y == q.x + q.y) || (x - y == q.x - q.y);
	}

	bool operator!=(Queen const& q)const
	{
		return !(*this == q);
	}
};

class NQueenSolution
{
public:
	int nSolu;
	int nCheck;
	int N;

	Vector<Vector<Queen>> solutions;

	NQueenSolution(int s)
	{
		nSolu = 0, nCheck = 0;
		N = s;
	}
	void placeQueens();
	void showQueensPos();
};
