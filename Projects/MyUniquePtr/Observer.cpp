//#include<iostream>
//#include<vector>
//
//using namespace std;
//
//class Observer
//{
//public:
//	virtual void show(double temp, double humidity) = 0;
//};
//
//class Display : public Observer
//{
//public :
//	void show(double temp, double humidity)
//	{
//		cout << temp << " " << humidity << endl;
//	}
//};
//
//class WeatherStation
//{
//	double _temp;
//	double _humidity;
//	vector<Observer*> obList;
//
//public :
//	WeatherStation(double temp, double humidity) : _temp(temp), _humidity(humidity) {}
//	void updateData(double temp, double humidity)
//	{
//		_temp = temp;
//		_humidity = humidity;
//
//		notifyObserver();
//	}
//
//	void addObserver(Observer* ob)
//	{
//		obList.emplace_back(ob);
//	}
//	void notifyObserver()
//	{
//		for (auto ob : obList)
//		{
//			ob->show(_temp, _humidity);
//		}
//	}
//};
//int main()
//{
//	WeatherStation ws(2.6, 5.6);
//
//	Display d1;
//	ws.addObserver(&d1);
//
//	ws.updateData(5.9, 5.3);
//
//	Display d2;
//	ws.addObserver(&d2);
//
//	ws.updateData(110.2, 45.2);
//
//	return 0;
//}