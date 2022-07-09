
#include"main.h"
void change_password()//修改密码
{
	string p1, p2, p3;
	system("cls");
	cout << endl << "                 修改管理员密码." << endl << endl;
	cout << "请输入原密码:";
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
	{
		cout << "请输入新的密码:";

		cin >> p3;

		ofstream outfile("password.txt",ios::out);
		outfile << p3;
		outfile.close();
		cout << "管理员密码已修改.";
	}
	else
	cout << "密码错误！.";
	cout << endl;
	system("pause");
}
