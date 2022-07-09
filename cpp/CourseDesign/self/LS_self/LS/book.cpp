#include"header.h"
#include"book.h"

using namespace std;
int ii;
Book::Book()
{
	 Id    =  "0";
	 Name  =  "empty";
	 Author=  "empty";
	 Cat   =  "empty";
     Location = "empty";
	 Addr  =  "empty";
     Time  =  "empty";
	 Price=  "0";
	 Criticism= "empty";
}

Book::~Book() {}

//	         编号       书名      作者     分类号      位置     出版社    出版时间       单价    评论
Book::Book( string a, string b, string c, string d, string e, string f,  string g,  string h, string i)
{

             Id    =  a;
             Name  =  b;
             Author=  c;
             Cat   =  d;
             Location = e;
             Addr  =  f;
             Time  =  g;
             Price =  h;
             Criticism = i;
}
///////////////////////////////////////////////////////
string Book::get_Id()
{
	return Id;
}
string Book::get_Name()
{
	return Name;
}
string Book::get_Author()
{
	return Author;
}
string Book::get_Cat()
{
	return Cat;
}
string Book::get_Location()
{
	return Location;
}
string Book::get_Addr()
{
	return Addr;
}
string Book::get_Time()
{
	return Time;
}
string Book::get_Price()
{
	return Price;
}
string Book::get_Criticism()
{
      return Criticism;
}
///////////////////////////////////////////////
void Book::change( string a, string b, string c, string d, string e, string f,  string g,  string h,  string i)
{
	 Id    =  a;
	 Name  =  b;
	 Author=  c;
	 Cat   =  d;
     Location = e;
	 Addr  =  f;
     Time  =  g;
	 Price =  h;
	 Criticism = i;
}
void Book::display()
{
////////////////////////////////////////
	cout <<"*"<< setw(10) << Id;
	cout <<"   *"<< setw(10) << Name;
	cout <<"   *"<< setw(10) << Author ;
	cout <<"   *"<< setw(10) << Cat ;
	cout <<"   *"<< setw(10) << Location ;
	cout <<"   *"<< setw(10) << Addr ;
	cout <<"   *"<< setw(10) << Time;
	cout <<"   *"<< setw(10) << Price;
 	cout <<"   *"<< setw(10) << Criticism<<"*" ;
	cout << endl;//一条纪录
///////////////////////////////////////
}

int Book::length()
{
	int i = 0;
	string temp;
	ifstream fin("book.txt");
	while (getline(fin, temp))
		i += 1;
	fin.close();
	return i;
}

bool Book::canopen()
{
	ifstream fin1("book.txt");
	if (fin1)
		return 1;
	else
		return 0;
	fin1.close();
}
void Book::write(  )
{
	ofstream outfile("book.txt", ios::app);



	outfile << Id << "\t" << Name << "\t" << Author << "\t" <<Cat << "\t" << Location << "\t" <<Addr << "\t" <<Time << "\t"<<Price << "\t" <<Criticism<< endl;
	outfile.close();
}

void Book::read(int n)
{
	int i = 1;
	string temp, data[999], a[9];
	ifstream fin("book.txt");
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
	stream  >>Id >> Name >> Author >>Cat >>  Location >>Addr>>Time >>Price>>Criticism ;
	////////////////////

}
void Book::showbookh()
{
            cout <<"*"<< setw(10) << "编号";
		cout <<"   *"<< setw(10) <<"书名";
		cout <<"   *"<< setw(10) << "作者" ;
		cout <<"   *"<< setw(10) << "分类号";
		cout <<"   *"<< setw(10) << "位置" ;
		cout <<"   *"<< setw(10) << "出版社" ;
		cout <<"   *"<< setw(10) << "出版时间";
		cout <<"   *"<< setw(10) << "价格";
		cout <<"   *"<< setw(10) << "反馈"<<"*" ;
		cout << endl;                                            //一条纪录
}
