
#include"main.h"
bool is_same_book_name(string n)//不用
{
	int i;
	bool success = 0;
	Book a[999];
	Book c;
	for (i = 0; i < c.length(); i++)
	{
		a[i].read(i);
		if (a[i].get_Name() == n)
		{
			cout << "已经存在此书名." << endl;
	int success;
			success = 1;
		}
	}
	return success;
}
