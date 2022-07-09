
#include"main.h"
void mag_student()
{
	int i, id, year;
	char choice;
	bool success = 0, success2 = 0;
	string name, pass, gend, tele, addr;
	Student a[50];
	Student s;
	do {
		system("cls");

    cout << endl;
	cout <<"                  ***************************************" << endl;
	cout <<"                  ***              学生管理           ***" << endl;
	cout <<"                  ***************************************" << endl;
	cout <<"                  ***            请选择功能：         ***" << endl;
    cout <<"                  ***                                 ***" << endl;
	cout <<"                  ***          1 查询学生信息         ***" << endl;
    cout <<"                  ***                                 ***" << endl;
 	cout <<"                  ***          2 添加学生信息         ***" << endl;
    cout <<"                  ***                                 ***" << endl;
	cout <<"                  ***          3 修改学生信息         ***" << endl;
    cout <<"                  ***                                 ***" << endl;
	cout <<"                  ***          4 删除学生信息         ***" << endl;
   	cout <<"                  ***                                 ***" << endl;
	cout <<"                  ***************************************" << endl;

		cin >> choice;
		cout << "请输入学生ID:";
		cin >> id;
		getchar();
		can_open(s);
		//////////////////////////////////////////////////////////////////查询
		if (choice == '1')
		{
			success2 = 1;
			fflush(stdin);
			for (i = 0; i < s.length(); i++)
				a[i].read(i);
			for (i = 0; i < s.length(); i++)
				if (id == a[i].get_id())
				{
					system("cls");
	                cout << setw(10) <<"姓名" << setw(10) <<"账号" << setw(10) <<"年级" << setw(10) <<"性别" << setw(12) <<"电话"   << setw(10) <<"地址"  <<endl;
					a[i].display();
					success = 1;
				}
			if (!success)
				cout << "不能找到该学生信息.";
		}
		//////////////////////////////////////////////////////////////////添加
		else if (choice == '2')
		{
			success2 = 1;
			fflush(stdin);
			for (i = 0; i < s.length(); i++)
			{
				a[i].read(i);
				if (id == a[i].get_id())
					success = 1;
			}
			if (success)
				cout << "已存在改学生账号信息";
			else
			{
				do {
					cout << "请输入姓名:";
					getline(cin, name);
				} while (is_same_student_name(name));
				cout << "请输入密码:";
				getline(cin, pass);

				do {
					cout << "输入学生是哪个年级? (1-4)";
					cin >> year;
				} while (year < 1 || year>4);
				fflush(stdin);

				do {
					cout << "请输入性别:" << endl << " 输入 'male' 或 'female'  :";
					getline(cin, gend);
				} while (!(gend == "male" || gend == "female"));

				do {
					cout << "请输入电话号码:";
					getline(cin, tele);
				} while (is_same_student_tele(tele));

				do {
					cout << "请输入地址:";
					getline(cin, addr);
				} while (is_same_student_addr(addr));

				s.change(id, year, name, pass, gend, tele, addr);
				s.add_student();
				s.write();
				system("cls");
				cout << "学生信息已保存." << endl << endl;
				s.display();
				}
		}
			//////////////////////////////////////////////////////////////////修改
		else if (choice == '3')          //修改我的信息
		{
			success2 = 1;
			fflush(stdin);
			int l, n;
			l = s.length();
			for (i = 0; i < l; i++)
			{
				a[i].read(i);
				if (id == a[i].get_id())
				{
					n = i;
					success = 1;
				}
			}
			if (success)
			{
				do {
					cout << "请输入新的账户名 " << id << ":";
					getline(cin, name);
				} while (is_same_student_name(name));
				pass = a[n].get_pass();
				do {
					cout << "请输入年级? (1-4)";
					cin >> year;
				} while (year < 1 || year>4);
				fflush(stdin);
				do {
					cout << "请输入性别:" << endl << " 'male' or 'female'  :";
					getline(cin, gend);
				} while (!(gend == "male" || gend == "female"));
				do {
					cout << "请输入新的电话号码:";
					getline(cin, tele);
				} while (is_same_student_tele(tele));
				do {
					cout << "请输入新的地址:";
					getline(cin, addr);
				} while (is_same_student_addr(addr));
				a[n].change(id, year, name, pass, gend, tele, addr);
				ofstream fout("student.txt");
				fout.close();
				for (i = 0; i < l; i++)
					a[i].write();
				system("cls");
				cout << "学生信息修改完成！" << endl << endl;
				a[n].display();
			}
			else
				cout << "The student " << id << " cannot be found.";
		}
		//////////////////////////////////////////////////////////////////删除
		else if (choice == '4')
		{
			success2 = 1;
			fflush(stdin);
			int n, l = s.length();
			for (i = 0; i < l; i++)
			{
				a[i].read(i);
				if (id == a[i].get_id())
				{
					n = i;
					success = 1;
				}
			}
			if (success)
			{
				a[n].sub_student();
				ofstream fout("student.txt");
				fout.close();
				for (i = 0; i < l; i++)
					if (i != n)
						a[i].write();
				system("cls");
				cout << "学生信息已删除." << endl << endl;
				a[n].display();
			}
			else
				cout << "The student " << id << " cannot be found.";
		}
		else
		{
			cout << "输入错误，请重新输入." << endl;
			system("pause");
		}
	} while (!success2);
	cout << endl;
	system("pause");
}
