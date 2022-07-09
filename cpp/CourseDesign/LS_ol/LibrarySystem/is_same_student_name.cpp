
#include"main.h"

bool is_same_student_name(string n)
{
	int i;
	bool success = 0;
	Student a[999];
	Student s;
	for (i = 0; i < s.length(); i++)
	{
		a[i].read(i);
		if (a[i].get_name() == n)
		{
			cout << "There exist the same name." << endl;
			success = 1;
		}
	}
	return success;
}
