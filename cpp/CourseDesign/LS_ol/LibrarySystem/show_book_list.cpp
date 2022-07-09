#include"main.h"

void show_book_list()
{
	Book a[100];
	Book c;
	int i;
	system("cls");
	cout << endl << "*****************************************************Í¼ÊéÐÅÏ¢*************************************************" << endl << endl;
	can_open(c);

	showbookh();
	for (i = 0; i < c.length(); i++)
	{
		a[i].read(i);
		a[i].display();
	}
	cout << endl;
	system("pause");
}
