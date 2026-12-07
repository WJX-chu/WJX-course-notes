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

    void copyFrom(T const* A, Rank n)
    {
        _elem = new T[_capacity = 2 * n];
        _size = 0;
        for(Rank i = 0; i < n; i++)
            _elem[_size++] = A[i];
    }

    int insert(int r, T const& e)
    {
        if(_size >= _capacity) {
            T* oldElem = _elem;
            _elem = new T[_capacity = 2 * _capacity];
            for(int i = 0; i < _size; i++) {
                _elem[i] = oldElem[i];
            }
            delete[] oldElem;
        }

        for(int i = _size; i > r; i--) {
            _elem[i] = _elem[i-1];
        }
        _elem[r] = e;
        _size++;
        return r;
    }

    T& operator[](Rank r) const
    {
        return _elem[r];
    }

    Vector<T>& operator=(Vector<T> const& V)
    {
        if (_elem)
            delete[]_elem;
        copyFrom(V._elem, 0, V._size);
        return *this;
    }

    int insert(T const& e)
    {
        return insert(_size, e);
    }

    Vector()
    {
        _elem = new T[_capacity = default_capacity];
        _size = 0;
    }

    Vector(T v, int c = default_capacity, int s = 0)
    {
        _elem = new T[_capacity = c];
        for (_size = 0; _size < s; _elem[_size++] = v);
    }

    Vector(T const* A, Rank n)
    {
        copyFrom(A, 0, n);
    }

    Vector(Vector<T> const& V)
    {
        copyFrom(V._elem, V._size);
    }

    ~Vector()
    {
        delete[] _elem;
    }
};