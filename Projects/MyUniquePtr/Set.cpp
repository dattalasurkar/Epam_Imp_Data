//// Iterator invalidation
//
//#include<iostream>
//
//#include<set>
//#include <memory>
//
//using namespace std;
//
//int main()
//{
//	set<int> s = { 3,5, 6, 7,8 };
//	for (auto it = s.begin(); it != s.end(); it++)
//	{
//
//		if (*it == 5 || *it == 7)
//			it = s.erase(it);
//		cout << *it<<endl;
//	}
//
//	cout << "shared ptr " << endl;
//	shared_ptr<int> sptr = shared_ptr<int>(new int(10));
//
//
//	//shared_ptr<int> p2 = sptr;
//
//	weak_ptr<int> wptr = sptr;
//
//	sptr.reset();
//	shared_ptr<int> p3 = wptr.lock();
//
//	if (p3)
//		cout << "active" << endl;
//	cout << wptr.use_count() << endl;
//	cout << sptr.use_count()<< endl;
//
//
//	return 0;
//}