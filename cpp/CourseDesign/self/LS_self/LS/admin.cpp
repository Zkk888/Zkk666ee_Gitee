#include"header.h"
#include"admin.h"
Admin::Admin()
{
	 Id    =  "0";
	 Name  =  "empty";
	 Password=  "empty";
}

Admin::~Admin() {}

Admin::Admin( string a, string b, string c)
{

             Id    =  a;
             Name  =  b;
             Password =  c;

}
///////////////////////////////////////////////////////
string Admin::get_Id()
{
	return Id;
}
string Admin::get_Name()
{
	return Name;
}
string Admin::get_Password()
{
	return Password;
}

///////////////////////////////////////////////
void Admin::change( string a, string b, string c)
{
	 Id    =  a;
	 Name  =  b;
	 Password=  c;

}
void Admin::display()
{
////////////////////////////////////////
	cout <<"*"<< setw(10) << Id;
	cout <<"   *"<< setw(10) << Name;
 	cout <<"   *"<< setw(10) <<Password<<"*" ;
	cout << endl;//一条纪录
///////////////////////////////////////
}

int Admin::length()
{
	int i = 1;
	string temp;
	ifstream fin("admin.txt");
	while (getline(fin, temp))
		i += 1;
	fin.close();
	return i;
}

bool Admin::canopen()
{
	ifstream fin1("admin.txt");
	if (fin1)
		return 1;
	else
		return 0;
	fin1.close();
}
void Admin::write(  )
{
	ofstream outfile("admin.txt", ios::app);



	outfile << Id << "\t" << Name << "\t" << Password<<endl;
	outfile.close();
}

void Admin::read(int n)
{
	int i = 1;
	string temp, data[999], a[9];
	ifstream fin("admin.txt");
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
	stream  >>Id >> Name >> Password ;
	////////////////////

}
void Admin::showAdmin()
{
            cout <<"*"<< setw(10) << "账号";
		cout <<"   *"<< setw(10) <<"姓名";
		cout <<"   *"<< setw(10) << "密码"<<"*" ;
		cout << endl;                                            //一条纪录
}

