#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>

using namespace std;


void PrintTXT(const char* fname);
int DeleteBrackets(string& s);
bool Process(const char* Input, const char* output);

void PrintTXT(const char* fname)
{
	ifstream fin(fname);
	string s;

	if (!fin.is_open()) {
		cout << "File " << fname << " not found!" << endl;
		return;
	}

	while (getline(fin, s))
	{
		cout << s << endl;
	}
	cout << endl;
}
int DeleteBrackets(string& s)
{
	size_t openPos, closePos;

	while ((openPos = s.find('(')) != -1)
	{
		closePos = s.find(')', openPos);
		if (closePos == -1)
		{
			cerr << "Error: no closing bracket" << endl;
			return -1;
		}

		size_t nextOpen = s.find('(', openPos + 1);
		if (nextOpen != -1 && nextOpen < closePos)
		{
			cerr << "Error: nested brackets" << endl;
			return -1;
		}
		s.erase(openPos, closePos - openPos + 1);
	}
	return 0;
}
bool Process(const char* input, const char* output)
{
	ifstream fin(input);
	if (!fin.is_open()) 
		return false;

	ofstream fout(output);
	string line;

	while(getline(fin,line))
	{
		int result = DeleteBrackets(line);

		if (result != 0)
		{
			cout << "Processing stopped due to error." << endl;
			fin.close();
			fout.close();
			return false;
		}
		fout << line << endl;
	}
	fin.close();
	fout.close();
	return true;
}



int main()
{
	const char* input = "t1.txt";
	const char* output = "t2.txt";

	PrintTXT(input);

	if (Process(input, output))
	{
		cout << "Success" << endl;
		PrintTXT(output);
	}
	else
		cerr << "Prosessing is failed" << endl;
	cin.get();
	return 0;
}
