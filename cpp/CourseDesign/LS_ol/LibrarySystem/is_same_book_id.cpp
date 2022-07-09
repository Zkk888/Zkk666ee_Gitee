#include"main.h"
bool is_same_book_id(string n)//判断输入的ID编号是否重复
{
	int i;
	bool success = 0;
	Book a[999];
	Book s;
	for (i = 0; i < s.length(); i++)
	{
		a[i].read(i);
		if (a[i].get_Id()== n)
		{
			cout << "存在相同的编号." << endl;
			success = 1;
		}
	}
	return success;
}
