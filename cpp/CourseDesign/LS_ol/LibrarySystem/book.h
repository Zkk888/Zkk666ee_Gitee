#ifndef BOOK_H_INCLUDED
#define BOOK_H_INCLUDED


#include<iostream>
#include<fstream>
#include<string>
#include<sstream>
#include <iomanip>
using namespace std;


class Book
{
private:
      string Id;
	string Name;
	string Author;
	string Cat;
    string Location;
	string Addr;
    string Time;
	string Price;
public:
	Book();
	~Book();
	//	     编号       书名      作者     分类号      位置     出版社    出版时间       单价
	Book (  string a, string b, string c, string d, string e, string f,  string g,  string h  );
	string get_Id();
	string get_Name();
	string get_Author();
	string get_Location();
	string get_Cat();
	string get_Addr();
      string get_Time();
	string get_Price();

	void change( string a, string b, string c, string d, string e, string f,  string g,  string h  );

	void display();
	int length();                    //书籍本数
	bool canopen();                  //辅助判断
	void write();                    //增添书籍
	void read(int n);                //读取书籍

};
#endif // BOOK_H_INCLUDED
