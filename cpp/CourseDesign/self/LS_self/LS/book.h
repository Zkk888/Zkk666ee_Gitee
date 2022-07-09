#ifndef BOOK_H_INCLUDED
#define BOOK_H_INCLUDED
#include"header.h"
using namespace std;
class Book
{
public:
      string Id;
	string Name;
	string Author;
	string Cat;
      string Location;
	string Addr;
      string Time;
	string Price;
	string Criticism;
public:
	Book();
	~Book();
	//	     编号       书名      作者     分类号      位置     出版社    出版时间       单价        评论
	Book (  string a, string b, string c, string d, string e, string f,  string g,  string h,  string i);
	string get_Id();
	string get_Name();
	string get_Author();
	string get_Location();
	string get_Cat();
	string get_Addr();
      string get_Time();
	string get_Price();
	string get_Criticism();
	void change( string a, string b, string c, string d, string e, string f,  string g,  string h,  string i);

	void display();                  //展示书籍
	int length();                    //书籍本数
	bool canopen();                  //辅助判断
	void write();                    //增添书籍
	void read(int n);                //读取书籍
	void showbookh();                //辅助美化
};
#endif // BOOK_H_INCLUDED
