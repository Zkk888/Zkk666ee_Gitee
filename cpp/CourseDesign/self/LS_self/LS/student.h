#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED
#include"header.h"
#include"book.h"
class Student
{
public:
      string Id;
	string Name;
	string Grade;
	string Class;
      string Age;
	string Phone;
      string QQ;
	string Email;
	string Intro;
	Book book[10];
	int num;
public:
	Student();
	~Student();
	//	     ID         姓名       年级      班级       年龄       电话     QQ         邮件         简介
	Student (  string a, string b, string c, string d, string e, string f,  string g,  string h,  string i);
	string get_Id();
	string get_Name();
	string get_Grade();
	string get_Class();
	string get_Age();
	string get_Phone();
      string get_QQ();
	string get_Email();
	string get_Intro();
	void change( string a, string b, string c, string d, string e, string f,  string g,  string h,  string i);

	void display();                  //个人主页
	int length();                    //人数
	bool canopen();                  //辅助判断
	void write();                    //增添学生
	void read(int n);                //读取数据
	void readBorrowBooks();           //已借阅的书籍
	void showStudent();                //辅助美化
};


#endif // STUDENT_H_INCLUDED
