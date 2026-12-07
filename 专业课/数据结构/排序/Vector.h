#pragma once
#define default_capacity 100
typedef int Rank;

template<typename T>class Vector
{
public:
	Rank  _size; 
	int _capacity; 
	T* _elem; 

	void copyFrom(T const* A, Rank lo, Rank hi)
	{
		_elem = new T[_capacity = 2 * (hi - lo)];
		_size = 0;
		while (lo < hi)
			_elem[_size++] = A[lo++];
	}

	void merge(Rank lo, Rank mi, Rank hi)
	{
		T* A = _elem + lo;
		int lb = mi - lo;
		T* B = new T[lb];
		for (Rank i = 0; i < lb; B[i] = A[i++]);
		int lc = hi - mi;
		T* C = _elem + mi;
		for (Rank i = 0, j = 0, k = 0; (j < lb) || (k < lc);)
		{
			if ((j < lb) && (!(k < lc) || (B[j] <= C[k])))A[i++] = B[j++];
			if ((k < lc) && (!(j < lb) || (C[k] <= B[j])))A[i++] = C[k++];
		}
		delete[]B;
	}

	void mergeSort(Rank lo, Rank hi)
	{
		if (hi - lo < 2)return;
		int mi = (lo + hi) / 2;
		mergeSort(lo, mi);
		mergeSort(mi, hi);
		merge(lo, mi, hi);
	}

	int insert(int r, T const& e)
	{
		//expand();
		for (size_t i = _size; i > r; i--)
		{
			_elem[i] = _elem[i - 1];
			_elem[r] = e;
			_size++;
		}
		return r;
	}

	int insert(T const& e)
	{
		return this->insert(_size, e);
	}

	Vector(int c = default_capacity, int s = 0, T v = 0)
	{
		_elem = new T[_capacity = c];
		for (_size = 0; _size < s; _elem[_size++] = v);
	}

	Vector(T const*A,Rank n)
	{
		copyFrom(A, 0, n);
	}

	Vector(Vector<T> const& V)
	{
		copyFrom(V._elem, V.size);
	}

	~Vector()
	{
		delete[] _elem;
	}
};