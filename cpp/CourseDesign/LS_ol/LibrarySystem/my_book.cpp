
#include"main.h"
void my_book(int n)
{
	int i, l;
	Student a[999];
	Student s;
	system("cls");
	cout << endl << "                     检查我的书籍信息和年级" << endl << endl;
	can_open(s);
	l = s.length();
	for (i = 0; i < l; i++)
		a[i].read(i);
	cout << "                                                        Welcome," << a[n].get_name() << endl << endl;
	a[n].read_book();
	cout << "Book ID\tGrade" << endl << endl;
	a[n].display_book();
	system("pause");
}
