#include"main.h"

bool is_administrator()//管理员密码判断
{
	string p1, p2;
	getchar();
	cout << "初始密码为123:";
	cout << "请输入密码:";
	 cout << endl;
	getline(cin, p1);
	ifstream infile("password.txt");

	if (!infile)
	{
		cout << endl << "Out of service" << endl;
		cout << "Please press enter to exit." << endl;
		system("pause");
		exit(0);
	}
	getline(infile, p2);
	infile.close();
	if (p1 == p2)
		return 1;
	else
		return 0;
}
