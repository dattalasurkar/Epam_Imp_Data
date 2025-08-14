//#include<iostream>
//#include<mutex>
//#include<thread>
//#include<condition_variable>
//#include<vector>
//#include <algorithm>
//using namespace std;
//
//int counter = 1;
//mutex mtx;
//condition_variable cv;
//
//void printOdd()
//{
//	while (counter <= 100)
//	{
//		std::unique_lock<std::mutex> lock(mtx);
//		cv.wait(lock, [] { return counter % 2 == 1; });
//		cout << counter << endl;
//		counter++;
//		cv.notify_one();
//	}
//}
//
//void printEven()
//{
//	while (counter <= 100)
//	{
//		std::unique_lock<std::mutex> lock(mtx);
//		cv.wait(lock, [] { return counter % 2 == 0; });
//		cout << counter << endl;
//		counter++;
//		cv.notify_one();
//	}
//}
//int main() {
//
//	thread evenTh(printEven);
//	thread oddTh(printOdd);
//
//	evenTh.join();
//	oddTh.join();
//
//
//	vector<int> vect = { 2, 4, 6, 7, 9 };
//	std::transform(vect.begin(), vect.end(), vect.begin(), [](int val) { return val * val; });
//
//	int count = std::count(vect.begin(), vect.end(), 16);
//
//	cout << endl << "count = "<<count << endl;
//
//	for (auto val : vect)
//		cout << val << endl;
//
//	int* p = (int*)malloc(10 * sizeof(int));
//
//	int* q = (int*)calloc(10, sizeof(int));
//
//	realloc(q, 20 * sizeof(int));
//
//	return 0;
//}
//
