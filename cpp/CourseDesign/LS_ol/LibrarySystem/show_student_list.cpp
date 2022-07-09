#include"main.h"

void show_student_list()
{
	Student a[100];
	Student s;
	int i;
	system("cls");
	cout << endl << "  ******************学生信息*******************" << endl << endl;
	can_open(s);

	cout << setw(10) << "账户名"  << setw(10) <<"账号"     << setw(10) <<  "年级"<< setw(10) <<"性别" << setw(12) <<"电话"<< setw(10) <<"地址"  <<endl;
	for (i = 0; i < s.length(); i++)
	{
		a[i].read(i);
		a[i].display();
	}
	cout << endl;
	system("pause");
}
