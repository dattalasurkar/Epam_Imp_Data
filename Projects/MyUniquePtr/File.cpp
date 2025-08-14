#include<iostream>
#include<fstream>
#include<string>
using namespace std;

int main()
{
	ifstream inputFile("data.txt");
	ofstream outFile("output.txt", iostream::app);
	if (inputFile.is_open() && outFile.is_open())
	{
		string line;
		while (getline(inputFile,line))
		{
			outFile << line<<endl;
		}
		inputFile.close();
		outFile.close();
	}
	else
	{
		cout << "unable to open file";
	}
	return 0;
}