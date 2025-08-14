//#include<iostream>
//#include<memory>
//
//using namespace std;
//
//class USBPort
//{
//public :
//	virtual void connectUSB() = 0;
//};
//
//class EthernetPort
//{
//public :
//	void connectEthernet()
//	{
//		cout << " Ethernet connected";
//	}
//};
//
//class EthernetAdapter : public USBPort
//{
//	EthernetPort* adaptee;
//public :
//	EthernetAdapter(EthernetPort* ptr) : adaptee(ptr){}
//	void connectUSB()
//	{
//		adaptee->connectEthernet();
//	}
//};
//int main()
//{
//	EthernetPort* eport = new EthernetPort();
//	EthernetAdapter EthAdapter(eport);
//	EthAdapter.connectUSB();
//
//	delete eport;
//	return 0;
//}