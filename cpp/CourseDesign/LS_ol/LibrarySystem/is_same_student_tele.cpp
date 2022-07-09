

#include"main.h"
bool is_same_student_tele(string n)
{
	int i;
	bool success = 0;
	Student a[999];
	Student s;
	for (i = 0; i < s.length(); i++)
	{
		a[i].read(i);
		if (a[i].get_tele() == n)
		{
			cout << "´æÔÚÏàÍ¬ºÅÂë." << endl;
			success = 1;
		}
	}
	return success;
}
