#include"header.h"
#include"book.h"
#include"curd.h"
using namespace std;

CURD::CURD(){}
CURD::~CURD(){}
      int i,number;
	string tem;
	string id, name, author, cat ,  location ,addr,  time ,price,criticism;
	char choice;
	bool tempi = 0, tempi2 = 0;
void CURD::readBook()
{
      cout << "请输入图书的编号、书名或作者进行查找！";
	    	cin >> tem;
			tempi2 = 1;
			fflush(stdin);
			for (i = 1; i < c.length()+1; i++)
				a[i].read(i);                        //索引从1开始（第一行）

			for (i = 1; i < c.length()+1; i++)
				if (tem == a[i].get_Id()||tem == a[i].get_Name()||tem == a[i].get_Author())
				{
					system("cls");
				      c.showbookh();
					a[i].display();
					tempi = 1;
					system("pause");
				}

			if (!tempi)
				cout << "不能找到此书.";
				system("pause");
}
void CURD::createBook()
{
      cout << "请输入图书的编号";
	    	cin >> id;
			tempi2 = 1;
			fflush(stdin);
			for (i = 1; i < c.length()+1; i++)
			{
				a[i].read(i);
				if (id == a[i].get_Id())
					tempi = 1;
			}
			if (tempi){
				cout << "已存在此编号书籍！";
				system("pause");
			}else
			{
    					cout << "请输入图书的书名:";
                            cin >> name;
						cout << "请输入图书的作者:";
                            cin >> author;
						cout << "请输入图书的分类号:";
							cin >> cat;
						cout << "请输入图书的位置:";
							cin >> location;
						cout << "请输入图书的出版社:";
							cin >> addr;
						cout << "请输入图书的出版时间:";
							cin >> time;;
						cout << "请输入图书的价格:";
							cin >> price;
                                    cout << "请输入您的反馈: ";
                                          cin >> criticism;
				c.change(id, name, author, cat ,  location ,addr,  time ,  price, criticism);
                        c.write();
				system("cls");
				cout << "                   图书已保存!." << endl << endl;
                        c.showbookh();
				c.display();
				system("pause");
			}
}
void CURD::updateBook()
{
      cout << "请输入要修改的图书的编号：";
	    	cin >> id;
			tempi2 = 1;
			fflush(stdin);
			int l ,n        ;
			l = c.length();
			for (i = 1; i < l+1; i++)
			{
				a[i].read(i);
				if (id == a[i].get_Id())
				{
					n = i;
					tempi = 1;
				}
			}
			if (tempi)
			{

				cout << "编号修改为:";
				    cin >> id;
				cout << "书名修改为:";
					cin >> name;
				cout << "作者修改为:";
					cin >> author;
				cout << "分类号修改为:";
					cin >> cat;
				cout << "位置修改为:";
					cin >>location;
				cout << "出版社修改为:";
					cin >> addr;
				cout << "出版时间修改为:";
					cin >> time;
				cout << "价格修改为:";
					cin >> price;
                        cout << "反馈修改为:";
                              cin >> criticism;

				a[n].change(id, name, author, cat ,  location ,addr,  time ,  price, criticism);
				ofstream fout("book.txt");
				fout.close();
				for (i = 1; i < l+1; i++)
					a[i].write();
				system("cls");
				cout << "已修改此书！" << endl << endl;
				a[n].display();
				system("pause");
			}
			else
				cout << "编号为 " << id << " 的书未找到！";
				system("pause");
}
void CURD::deleteBook()
{
      {
      cout << "请输入要删除的图书的编号：";
	    	cin >> id;
	    	stringstream ss;
	    	ss << id;
	    	ss >> number;
	    	if(number){
                              tempi2 = 1;
                              fflush(stdin);
                              int n, l = c.length();
                              for (i = 1; i < l+1; i++)
                              {
                                    a[i].read(i);
                                    if (id == a[i].get_Id())
                                    {
                                          n = i;
                                          tempi = 1;
                                    }
                              }
                              if (tempi)
                              {
                                    ofstream fout("book.txt");
                                    fout.close();
                                    for (i = 1; i < l+1 ; i++)
                                          if (i != n)
                                                a[i].write();
                                    system("cls");
                                    cout << "已删除此书！" << endl << endl;
                                    a[n].display();
                                    system("pause");
                              }
                              else{
                                    cout << "编号为" << id << " 的书未发现！.";
                                    system("pause");
                        }
	    	}else
		{
			cout << "输入错误，请重新输入" << endl;
			system("pause");
		}

	} while (!tempi2);
	cout << endl;
	//system("pause");
}
void CURD::showbaForm()
{
      fflush(stdin);
      int n;
      int l = c.length();
      for (i = 1; i < l+1; i++)
      {
            a[i].read(i);
      }
      for(i = 1; i<l+1 ; i++){
            a[i].display();
            }
            system("pause");
}
void CURD::showCrit()
{
      fflush(stdin);
      int n, l = c.length();
      for (i = 1; i < l+1; i++)
      {
            a[i].read(i);
      }
      for(i = 1; i<l+1 ; i++){
            string b;
            b= a[i].get_Criticism();
            cout<<b;
            }
            system("pause");
}
