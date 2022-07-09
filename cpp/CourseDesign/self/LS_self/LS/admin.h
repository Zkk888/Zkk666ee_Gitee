#ifndef ADMIN_H_INCLUDED
#define ADMIN_H_INCLUDED
#include"header.h"
#include"book.h"
class Admin
{
public:
      string Id;
	string Name;
	string Password;
public:
	Admin();
	~Admin();
	Admin (  string a, string b, string c);
	string get_Id();
	string get_Name();
	string get_Password();

	void change( string a, string b, string c);
	void display();                  //主页
	int length();                    //人数
	bool canopen();                  //辅助判断
	void write();                    //增添
	void read(int n);                //读取数据
	void showAdmin();                //辅助美化
};


#endif // STUDENT_H_INCLUDED
