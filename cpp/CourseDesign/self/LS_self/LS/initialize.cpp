#include"initialize.h"
using namespace std;
Initialize::Initialize(){}
Initialize::~Initialize(){}

void Initialize::initialize()
{
      ifstream infile1("book.txt");
	if (!infile1)
	{
		ofstream outfile1("book.txt");
		outfile1.close();
	}
	infile1.close();
	ifstream infile2("student.txt");
	if (!infile2)
	{
		ofstream outfile2("student.txt");
		outfile2.close();
	}
	infile2.close();
	ifstream infile3("admin.txt");
	if (!infile3)
	{
		ofstream outfile3("admin.txt");
		outfile3<<"111"<<"\t"<<"zjr"<<"\t"<<"111";
		outfile3.close();
	}
	infile3.close();
	ifstream infile4("borrowedbook.txt");
	if (!infile4)
	{
		ofstream outfile4("borrowedbook.txt");
		outfile4.close();
	}
	infile4.close();
	ifstream infile5("password.txt");
	if (!infile5)
	{
		ofstream outfile5("password.txt");
		outfile5.close();
	}
	infile5.close();
}
