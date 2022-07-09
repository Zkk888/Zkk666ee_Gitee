 #include"header.h"
#include"admin.h"
 bool is_Admin(int *n)//管理员登录密码判断
{
	Admin a[100];
	Admin s;
	string p1, p2;
	int i;
	bool success = 0;
	getchar();
    cout << "初始账户为111,密码为111";
   // cout << endl;
	cout << "请输入你的账户名:";

	getline(cin , p1);
	cout << "请输入你的密码:";

	getline(cin , p2);
	//can_open(s);
	for (i = 1; i < s.length()+1; i++)
	{
		a[i].read(i);
		if (a[i].get_Id() == p1 && a[i].get_Password() == p2)
		{
			*n = i;
			success = 1;
		}
	}
	return success;
}
