
#include"main.h"
void give_mark()
{
      stringstream ss;

      int i, j, k = 0, temp;
      string id;
	bool success = 0;
	vector<int> student, mark;
	Student a[999];
	Student s;
	Book b[999];
	Book c;
	system("cls");
	cout << endl << "                     Give Marks" << endl << endl;
	cout << "Please input the ID number of book:";
	cin >> id;
	for (i = 0; i < c.length(); i++)
	{
		b[i].read(i);
		if (b[i].get_Id() == id);
			success = 1;
	}
	if (!success)
		cout << "The book " << id << " is not exist." << endl;
	else
	{
		cout << "These student(s) are your student(s):";
		for (i = 0; i < s.length(); i++)
		{
			a[i].read(i);
			a[i].read_book();
			for (j = 0; j < a[i].get_book().size(); j++)
//-----------------------------------------------------
                        ss<<a[i].get_book()[j];
                        string s1 = ss.str();
                        //------------------------------------将int转换为string
				if (id == s1 )
				{
					k += 1;
					cout << endl << k << ". " << a[i].get_name();
					student.push_back(i);
					break;
				}
		}
		cout << endl << "给出你的评论;" << endl;
		for (i = 0; i < k; i++)
		{
			cout << a[student[i]].get_name() << ":   ";
			cin >> temp;
			//----------------------
			ss<<temp;
			string s2 = ss.str();
			a[student[i]].change_book(id, s2);
		}
		for (i = 0; i < s.length(); i++)
			a[i].write_book();
		cout << endl << "评论成功!";
	}
	cout << endl;

	system("pause");
}
