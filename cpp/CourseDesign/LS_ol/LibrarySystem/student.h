#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED

#include<string>
#include<vector>
#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
using namespace std;

class Student
{
private:
	int id;                          //学生账号
	int year;                        //年级
	string name;
	string password;
	string gender;
	string telephone;
	string address;                  //姓名、性别、电话、地址
	vector<int> book;
	vector<int> grade;               //已借阅书籍和给出的评价
public:
	Student();
	~Student();
            // 账号   年级     姓名      密码      性别       电话      地址
	Student(int a, int b, string c, string d, string e, string f, string g);

	int get_id();
	int get_year();
	string get_name();
	string get_pass();
	string get_gend();
	string get_tele();
	string get_addr();
	vector<int> get_book();

	void change(int a, int b, string c, string d, string e, string f, string g);

	void display();
	int length();       //数量

	bool canopen();

	void write();
	void read(int n);                  //查找书籍
	void write_book();                //将借阅的书写入文件中
	void read_book();                 //读已经订阅的书
	void change_book(string a, string  b);    //更改书籍评论
	void add_book(int a);               //再借阅书籍
	void display_book();                //展示已借阅的书
	void add_student();              //修改个人信息
	void sub_student();              //查看个人信息
	bool is_same_book(int a);        //判断是否重复借阅
};

#endif // STUDENT_H_INCLUDED
