#include"header.h"
#include"student.h"
#include"curdstudent.h"


using namespace std;

CURDS::CURDS(){}
CURDS::~CURDS(){}
      int si,snumber,sj;
	string stem;
	string sid, sname, sgrade, sclasss ,  sage ,sphone,  sqq ,semail,sintro;
	char schoice;
	bool stempi = 0, stempi2 = 0;
void CURDS::readStu()
{
      cout << "请输入学生的ID、姓名进行查找！";
	    	cin >> stem;
			stempi2 = 1;
			fflush(stdin);
			for (si = 1; si < c.length()+1; si++)
				a[si].read(si);

			for (si = 1; si < c.length()+1; si++)
				if (stem == a[si].get_Id()||stem == a[si].get_Name())
				{
					system("cls");
				      c.showStudent();
					a[si].display();
					stempi = 1;
					system("pause");
				}

			if (!stempi)
				cout << "不能找到此学生.";
				system("pause");
}
void CURDS::createStu()
{
      cout << "请输入学生的ID";
	    	cin >> sid;
			stempi2 = 1;
			fflush(stdin);
			for (si = 1; si < c.length()+1; si++)
			{
				a[si].read(si);
				if (sid == a[si].get_Id())
					stempi = 1;
			}
			if (stempi){
				cout << "已存在此ID学生！";
				system("pause");
			}else
			{
    					cout << "请输入学生的名字:";
                            cin >> sname;
						cout << "请输入年级:";
                            cin >> sgrade;
						cout << "请输入班级:";
							cin >> sclasss;
						cout << "请输入年龄:";
							cin >> sage;
						cout << "请输入电话:";
							cin >> sphone;
						cout << "请输入qq:";
							cin >> sqq;;
						cout << "请输入邮件:";
							cin >> semail;
                                    cout << "请输入个人简介: ";
                                          cin >> sintro;
				c.change(sid, sname, sgrade, sclasss , sage ,sphone, sqq ,  semail, sintro);
                        c.write();
				system("cls");
				cout << "                   学生已保存!." << endl << endl;
                        c.showStudent();
				c.display();
				system("pause");
			}
}
void CURDS::updateStu()
{
      cout << "请输入要修改的学生的ID：";
	    	cin >> sid;
			stempi2 = 1;
			fflush(stdin);
			int l ,n        ;
			l = c.length();
			for (si = 1; si < l+1; si++)
			{
				a[si].read(si);
				if (sid == a[si].get_Id())
				{
					n = si;
					stempi = 1;
				}
			}
			if (stempi)
			{

				cout << "ID修改为:";
				    cin >> sid;
				cout << "姓名修改为:";
					cin >> sname;
				cout << "年级修改为:";
					cin >> sgrade;
				cout << "班级修改为:";
					cin >> sclasss;
				cout << "年龄修改为:";
					cin >>sage;
				cout << "电话修改为:";
					cin >> sphone;
				cout << "qq修改为:";
					cin >> sqq;
				cout << "邮件修改为:";
					cin >> semail;
                        cout << "简介修改为:";
                              cin >> sintro;

				a[n].change(sid, sname, sgrade, sclasss ,  sage ,sphone,  sqq ,  semail, sintro);
				ofstream fout("student.txt");
				fout.close();
				for (si = 1; si < l+1; si++)
					a[si].write();
				system("cls");
				cout << "已修改此学生！" << endl << endl;
				a[n].display();
				system("pause");
			}
			else
				cout << "ID为 " << sid << " 的学生未找到！";
				system("pause");
}
void CURDS::deleteStu()
{
      {
      cout << "请输入要删除的学生的ID：";
	    	cin >> sid;
	    	stringstream ss;
	    	ss << sid;
	    	ss >> snumber;
	    	if(snumber){
                              stempi2 = 1;
                              fflush(stdin);
                              int n, l = c.length();
                              for (si = 1; si < l+1; si++)
                              {
                                    a[si].read(si);
                                    if (sid == a[si].get_Id())
                                    {
                                          n = si;
                                          stempi = 1;
                                    }
                              }
                              if (stempi)
                              {
                                    ofstream fout("student.txt");
                                    fout.close();
                                    for (si = 1; si < l +1; si++)
                                          if (si != n)
                                                a[si].write();
                                    system("cls");
                                    cout << "已删除此学生！" << endl << endl;
                                    a[n].display();
                                    system("pause");
                              }
                              else{
                                    cout << "编号为" << sid << " 的学生未发现！.";
                              system("pause");
                        }
	    	}else
		{
			cout << "输入错误，请重新输入" << endl;
			system("pause");
		}

	} while (!stempi2);
	cout << endl;
	//system("pause");
}
void CURDS::showbaForm()
{
      fflush(stdin);
      int n;
      int l = c.length();
      for (si = 1; si < l+1; si++)
      {
            a[si].read(si);
      }
      for(si = 1; si<l+1 ; si++){
            a[si].display();
            }
            system("pause");
}
void CURDS::showBorrowBook()
{
      fflush(stdin);
      int n, l = c.length();
      for (si = 0; si < l+1; si++)
      {
            a[si].readBorrowBooks();
            for(sj=0 ; sj<a[si].num ; sj++){
                  cout<<a[si].book[sj].Id<<a[si].book[sj].Author<<a[si].book[sj].Cat<<a[si].book[sj].Location<<a[si].book[sj].Addr<<a[si].book[sj].Time<<a[si].book[sj].Price<<a[si].book[sj].Criticism<<endl;
            }
      }
      system("pause");

           // Id >> Name >> Author >>Cat >>  Location >>Addr>>Time >>Price>>Criticism ;
}
