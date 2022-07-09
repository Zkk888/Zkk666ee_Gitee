#include"header.h"
#include"student.h"
using namespace std;
Student::Student()
{
	 Id    =  "0";
	 Name  =  "empty";
	 Grade=  "empty";
	 Class   =  "empty";
	 Age  =  "empty";
     Phone  =  "empty";
	 QQ=  "0";
	 Email= "empty";
	 Intro="empty";
}

Student::~Student() {}

	//	           ID         姓名       年级      班级       年龄       电话     QQ         邮件         简介
Student::Student( string a, string b, string c, string d, string e, string f,  string g,  string h, string i)
{

             Id    =  a;
             Name  =  b;
             Grade=  c;
             Class   =  d;
             Age = e;
             Phone  =  f;
             QQ  =  g;
             Email =  h;
             Intro = i;
}
///////////////////////////////////////////////////////
string Student::get_Id()
{
	return Id;
}
string Student::get_Name()
{
	return Name;
}
string Student::get_Grade()
{
	return Grade;
}
string Student::get_Class()
{
	return Class;
}
string Student::get_Age()
{
	return Age;
}
string Student::get_Phone()
{
	return Phone;
}
string Student::get_QQ()
{
	return QQ;
}
string Student::get_Email()
{
	return Email;
}
string Student::get_Intro()
{
      return Intro;
}
///////////////////////////////////////////////
void Student::change( string a, string b, string c, string d, string e, string f,  string g,  string h,  string i)
{
	 Id    =  a;
	 Name  =  b;
	 Grade=  c;
	 Class   =  d;
     Age = e;
	 Phone  =  f;
     QQ  =  g;
	 Email =  h;
	 Intro = i;
}
void Student::display()
{
////////////////////////////////////////
	cout <<"*"<< setw(10) << Id;
	cout <<"   *"<< setw(10) << Name;
	cout <<"   *"<< setw(10) << Grade ;
	cout <<"   *"<< setw(10) << Class ;
	cout <<"   *"<< setw(10) << Age ;
	cout <<"   *"<< setw(10) << Phone ;
	cout <<"   *"<< setw(10) << QQ;
	cout <<"   *"<< setw(10) << Email;
 	cout <<"   *"<< setw(10) <<Intro<<"*" ;
	cout << endl;//一条纪录
///////////////////////////////////////
}

int Student::length()
{
	int i = 0;
	string temp;
	ifstream fin("student.txt");
	while (getline(fin, temp))
		i += 1;
	fin.close();
	return i;
}

bool Student::canopen()
{
	ifstream fin1("student.txt");
	if (fin1)
		return 1;
	else
		return 0;
	fin1.close();
}
void Student::write(  )
{
	ofstream outfile("student.txt", ios::app);



	outfile << Id << "\t" << Name << "\t" << Grade << "\t" <<Class << "\t" << Age << "\t" <<Phone << "\t" <<QQ << "\t"<<Email << "\t" <<Intro<< endl;
	outfile.close();
}

void Student::read(int n)
{
	int i = 1;
	string temp, data[999], a[9];
	ifstream fin("student.txt");
	while (getline(fin, temp))
	{
		data[i] = temp;
		i += 1;
	}
	fin.close();
	istringstream stream(data[n]);
	/*
	for (i = 0; i < 9; i++)
	{
	      stream >> a[i];
		//a[i] = data[n].substr(0, data[n].find("\t"));
            //data[n].erase(0, data[n].find("\t") + 1);

	}


       Id    =  a[0];
	 Name  =  a[1];
	 Author=  a[2];
	 Cat   =  a[3];
       Location = a[4];
	 Addr  =  a[5];
       Time  =  a[6];
	 Price =  a[7];
	 Criticism = a[8];
      */
	stream  >>Id >> Name >> Grade >>Class >> Age >>Phone>>QQ >>Email>>Intro ;
	////////////////////

}
void Student::showStudent()
{
            cout <<"*"<< setw(10) << "ID";
		cout <<"   *"<< setw(10) <<"姓名";
		cout <<"   *"<< setw(10) << "年级" ;
		cout <<"   *"<< setw(10) << "班级";
		cout <<"   *"<< setw(10) << "年龄" ;
		cout <<"   *"<< setw(10) << "电话" ;
		cout <<"   *"<< setw(10) << "QQ";
		cout <<"   *"<< setw(10) << "邮件";
		cout <<"   *"<< setw(10) << "简介"<<"*" ;
		cout << endl;                                            //一条纪录
}
void Student::readBorrowBooks()
{
      int i = 1;
      int j = 0;
	string temp, data[999], a[9];
	ifstream fin("borrowedbook.txt");
	while (getline(fin, temp))
	{
		data[i] = temp;
		i += 1;
	}
	num=i;
	fin.close();
	for(j=0 ; j<i ; j++){
            istringstream stream(data[j]);
            stream  >>book[j].Id >> book[j].Name >> book[j].Author >>book[j].Cat >>  book[j].Location >>book[j].Addr>>book[j].Time >>book[j].Price>>book[j].Criticism ;	}


}
