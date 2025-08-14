//// MyUniquePtr.cpp : This file contains the 'main' function. Program execution begins and ends there.
////
//
//#include <iostream>
//
//using namespace std;
//
//template<typename T>
//class MyUniquePtr
//{
//private:
//    T* ptr;
//
//public:
//    MyUniquePtr(T* p = nullptr) : ptr(p) {}
//
//    MyUniquePtr(const MyUniquePtr&) = delete;
//    MyUniquePtr& operator = (const MyUniquePtr&) = delete;
//
//    //Move const
//    MyUniquePtr(MyUniquePtr&& other)
//    {
//        ptr = other.ptr;
//        other.ptr = nullptr;
//    }
//
//    MyUniquePtr& operator = (MyUniquePtr&& other) noexcept
//    {
//        if (this != &other)
//        {
//            delete[] ptr;
//            ptr = other.ptr;
//            other.ptr = nullptr;
//        }
//        return *this;
//    }
//
//    ~MyUniquePtr()
//    {
//        delete ptr;
//    }
//    T* get() const
//    {
//        return ptr;
//    }
//
//    T& operator *() const
//    {
//        return *ptr;
//    }
//
//    T* operator->() const
//    {
//        return ptr;
//    }
//
//    // Reset the pointer with a new value
//    void reset(T* p = nullptr) {
//        delete ptr;
//        ptr = p;
//    }
//};
//int main()
//{
//    std::cout << "Hello World!\n";
//
//    MyUniquePtr<int> p1 = new int(10);
//    MyUniquePtr<int> p2 = new int(100);
//    p2 = std::move(p1);
//
//    p1.reset(new int(20));
//
//    cout <<"out =" << *p1 << endl;
//
//    return 0;
//}
//
//// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
//// Debug program: F5 or Debug > Start Debugging menu
//
//// Tips for Getting Started: 
////   1. Use the Solution Explorer window to add/manage files
////   2. Use the Team Explorer window to connect to source control
////   3. Use the Output window to see build output and other messages
////   4. Use the Error List window to view errors
////   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
////   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
