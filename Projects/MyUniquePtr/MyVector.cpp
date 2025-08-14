//
//#include<iostream>
//#include<initializer_list>
//using namespace std;
//#include <vector>
//template <class T>
//class MyVector
//{
//	T* ptr;
//	size_t _size;
//	size_t _capacity;
//
//public :
//
//	~MyVector()
//	{
//		delete[] ptr;
//	}
//
//	MyVector(size_t n = 2) : ptr(new T[n]), _size(n), _capacity(n) { 
//	
//		for (int i = 0; i < _size; i++)
//			ptr[i] = T();
//	}
//
//	MyVector(initializer_list<T> list) : MyVector(list._size())
//	{
//		for (int i = 0; i < list._size(); i++)
//		{
//			ptr[i] = list[i];
//		}
//	}
//
//	//copy constructor
//	MyVector(const MyVector& other) : MyVector(other._capacity)
//	{
//		for (int i = 0; i < other._size; i++)
//		{
//			ptr[i] = other.ptr[i];
//		}
//	}
//
//	//copy assignment operator
//	MyVector& operator = (const MyVector& other)
//	{
//		if (this != &other)
//		{
//			delete[] ptr;
//			_size = 0;
//			_capacity = other._capacity;
//			ptr = new T[_capacity];
//			for (int i = 0; i < other._size; i++)
//			{
//				ptr[i] = other.ptr[i];
//			}
//		}
//
//		return *this;
//	}
//
//	//move constructor
//
//	MyVector(MyVector&& other) noexcept : ptr(other.ptr), _size(other._size), _capacity(other,_capacity)
//	{
//		other.ptr = nullptr;
//		other.size = 0;
//		other._capacity = 0;
//	}
//
//	// move assignment operator
//	MyVector& operator = (MyVector&& other) noexcept
//	{
//		if (this != &other)
//		{
//			delete[] ptr;
//			ptr = other.ptr;
//			_size = other._size;
//			_capacity = other._capacity;
//			other.ptr = nullptr;
//			other._size = 0;
//			other._capacity = 0;
//		}
//
//		return *this;
//	}
//
//	T& operator [] (size_t ind)
//	{
//		if (ind < _size)
//			return ptr[ind];
//		else throw runtime_error("index is not valid");
//	}
//
//	const T& operator [] (size_t ind) const
//	{
//		if (ind < _size)
//			return ptr[ind];
//		else throw runtime_error("index is not valid");
//
//
//	}
//	size_t size()
//	{
//		return _size;
//	}
//
//	T* get() 
//	{
//		return ptr;
//	}
//
//	T* operator ->()
//	{
//		return ptr;
//	}
//
//	const T* operator->() const
//	{
//		return ptr;
//	}
//
//	void resize(int sz)
//	{
//		if (sz <= _size)
//			return;
//
//		T* temp = new T[sz];
//		for (int i = 0; i < _size; i++)
//		{
//			temp[i] = ptr[i];
//		}
//		delete[] ptr;
//		ptr = temp;
//	}
//	void pushBack(T val)
//	{
//		if (_size == _capacity)
//		{
//			resize(_capacity * 2);
//		}
//		ptr[_size++] = val;
//		_capacity *= 2;
//	}
//};
//
//int main()
//{
//
//	MyVector<int> v1(20);
//	
//	for (int i = 0; i < v1.size(); i++)
//	{
//		cout << v1[i] << " ";
//	}
//	v1.pushBack(20);
//
//	MyVector<std::string> v2(5);
//
//	cout <<"str = "<< v2[3] << endl;
//	return 0;
//}