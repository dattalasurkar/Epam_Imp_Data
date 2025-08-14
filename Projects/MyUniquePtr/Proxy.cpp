//#include<iostream>
//#include<memory>
//
//using namespace std;
//
//class Image
//{
//public :
//	virtual void showImage() = 0;
//
//	virtual ~Image() = default;
//};
//
//class RealImage : public Image
//{
//public :
//	void showImage()
//	{
//		cout << "Real Image";
//	}
//
//};
//
//class ProxyImage : public Image
//{
//	unique_ptr<Image> ptr;
//public :
//	void showImage()
//	{
//		if (!ptr)
//			ptr = make_unique<RealImage>();
//
//		ptr->showImage();
//	}
//
//};
//
//int main()
//{
//	unique_ptr<ProxyImage> p = make_unique<ProxyImage>();
//	p->showImage();
//
//	unique_ptr<int> ptr = unique_ptr<int>(new int (10));
//
//	return 0;
//}