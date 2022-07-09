
#include"main.h"
void choose_book(int n)
{
	int i, l, m, id;
	bool success = 0;
	bool can_choose[999];
	Student a[999];
	Student s;
	Book b[999];
	Book c;
	system("cls");
	cout << endl << "                     ÒÑ½èÔÄÍ¼Êé" << endl << endl;
	can_open(s);
	can_open(c);
	l = c.length();
	for (i = 0; i < s.length(); i++)
	{
		a[i].read(i);
		a[i].read_book();
	}
	showbookh();
	for (i = 0; i < l; i++)
	{

			b[i].display();

	}

	system("pause");
}
