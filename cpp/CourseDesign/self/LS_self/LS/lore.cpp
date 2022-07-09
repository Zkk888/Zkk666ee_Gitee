#include"header.h"
#include"admin.h"
#include"lore.h"
using namespace std;
LORE::LORE(){}
LORE::~LORE(){}
bool LORE::is_admin(int *n)
{
      Admin a[100];
	Admin s;
	string p1, p2;
	int i;
	bool success = 0;
	getchar();
      cout << "初始账户为111，密码为111 ";

      cout << endl;
	cout << "请输入你的账户名:";

	getline(cin , p1);
	cout << "请输入你的密码:";

	getline(cin , p2);
	//can_open(s);
	for (i = 1; i < s.length()+1; i++)
	{
		a[i].read(i);
		if (a[i].get_Name() == p1 && a[i].get_Password() == p2)
		{
			*n = i;
			success = 1;
		}
	}
	return success;
}

