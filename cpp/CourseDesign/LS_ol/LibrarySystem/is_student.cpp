#include"main.h"
bool is_student(int *n)//学生登录密码判断
{
	Student a[100];
	Student s;
	string p1, p2;
	int i;
	bool success = 0;
	getchar();
	/************************/
    cout << "初始账户为111，密码为111 ";
	/*********************/
    cout << endl;
	cout << "请输入你的账户名:";

	getline(cin , p1);
	cout << "请输入你的密码:";

	getline(cin , p2);
	can_open(s);
	for (i = 0; i < s.length(); i++)
	{
		a[i].read(i);
		if (a[i].get_name() == p1 && a[i].get_pass() == p2)
		{
			*n = i;
			success = 1;
		}
	}
	return success;
}


