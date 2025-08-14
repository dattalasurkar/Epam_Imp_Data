//#include<iostream>
//#include<mutex>
//using namespace std;
//
//enum outputType {console, file, network};
//enum loggingType { error, warning, info };
//
//class OutputClass
//{
//public:
//	virtual void print(loggingType type, string log) = 0;
//};
//
//class Console : public OutputClass
//{
//public:
//	void print(loggingType type, string log)
//	{
//		cout << type <<" " << log << endl;
//	}
//};
//
//class File : public OutputClass
//{
//public:
//	void print(loggingType type, string log)
//	{
//		cout << type << " " << log << endl;
//	}
//};
//
//class Network : public OutputClass
//{
//public:
//	void print(loggingType type, string log)
//	{
//		cout << type << " " << log << endl;
//	}
//};
//
//class Create
//{
//public:
//	static unique_ptr<OutputClass> createOutput(outputType type)
//	{
//		switch (type)
//		{
//			case console:
//			{
//				return make_unique<Console>();
//			}
//			case file:
//			{
//				return make_unique<File>();
//			}
//			case network:
//			{
//				return make_unique<Network>();
//			}
//			default :
//				return nullptr;
//		}
//	}
//};
//
//class Logger
//{
//private :
//	Logger() {};
//	static unique_ptr<Logger> instance;
//	static mutex mtx;
//
//public:
//	Logger(const Logger&) = delete;
//	Logger& operator = (const Logger&) = delete;
//
//	static Logger* getInstance()
//	{
//		if (!instance)
//		{
//			std::lock_guard<mutex> lock(mtx);
//			if(!instance)
//				instance =  unique_ptr<Logger>(new Logger());
//		}
//		return instance.get();
//		
//	}
//
//	void printLog(outputType output, loggingType type, string log)
//	{
//		lock_guard<mutex> lock(mtx);
//		unique_ptr<OutputClass> optr = Create::createOutput(output);
//		if(optr)
//			optr->print(type, log);
//	}
//};
//
//unique_ptr<Logger> Logger::instance = nullptr;
//mutex Logger::mtx;
//
//int main()
//{
//	Logger *lPtr = Logger::getInstance();
//	lPtr->printLog(console, error, "console log");
//
//	lPtr->printLog(file, info, "file log");
//	lPtr->printLog(network, warning, "network log");
//
//	return 0;
//}