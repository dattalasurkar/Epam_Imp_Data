//
//#include <iostream>
//#include <map>
//#include <set>
//using namespace std;
//
//class Demo
//{
//	int id;
//public:
//	Demo(int _id) : id(_id) {}
//
//	int getId() const{
//		return id;
//	}
//};
//
//struct Comparator
//{
//	bool operator() (const Demo& lhs, const Demo& rhs)
//	{
//		return lhs.getId() < rhs.getId();
//	}
//};
//int main()
//{
//	Demo d1(10), d2(7);
//	std::map<Demo, int, Comparator> mp;
//
//	mp[d1]++;
//	mp[d2]++;
//}
//
//
//
//
//double power(double b, int e)
//{
//	int t = abs(e);
//	double ans = 1;
//
//	while (t > 0)
//	{
//		if (t & 1)
//		{
//			ans *= b;
//			t = t - 1;
//		}
//		else
//		{
//			b *= b;
//			t /= 2;
//		}
//	}
//	return ans;
//}
////int main()
////{
////
////	cout << power(2, 5);
////	return 0;
////}