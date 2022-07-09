
#include"main.h"

void mag_book()
{
	int i;
	string tem;
	string id, name, author, cat ,  location ,addr,  time ,price;
	char choice;
	bool tempi = 0, tempi2 = 0;

	Book a[50];
	Book c;
	do {
		fflush(stdin);//清空输入缓冲区
		system("cls");

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              图书管理           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 查找书籍           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***            2 添加书籍           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            3 修改书籍           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            4 删除书籍           ***" << endl;
   		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout << "Please input your choice:";
		cin >> choice;
		cout <<endl;
/***********************************************     查找图书      */
		if (choice == '1')
		{
			cout << "请输入图书的编号、书名或作者进行查找！";
	    	cin >> tem;
			tempi2 = 1;
			fflush(stdin);
			for (i = 0; i < c.length(); i++)
				a[i].read(i);

			for (i = 0; i < c.length(); i++)
				if (tem == a[i].get_Id()||tem == a[i].get_Name()||tem == a[i].get_Author())
				{
					system("cls");
				    showbookh();
					a[i].display();
					tempi = 1;
				}

			if (!tempi)
				cout << "不能找到此书.";
		}
/**********************************************        添加图书     **/
		else if (choice == '2')
		{
			cout << "请输入图书的编号";
	    	cin >> id;
			tempi2 = 1;
			fflush(stdin);
			for (i = 0; i < c.length(); i++)
			{
				a[i].read(i);
				if (id == a[i].get_Id())
					tempi = 1;
			}
			if (tempi)
				cout << "已存在此编号书籍！";
			else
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
				c.change(id, name, author, cat ,  location ,addr,  time ,  price);
               	c.write();
				system("cls");
				cout << "                   图书已保存!." << endl << endl;
                showbookh();
				c.display();
			}


		}

	/**********************************************      修改图书         **/
		else if (choice == '3')
		{
			cout << "请输入要修改的图书的编号：";
	    	cin >> id;
			tempi2 = 1;
			fflush(stdin);
			int l ,n        ;
			l = c.length();
			for (i = 0; i < l; i++)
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

				a[n].change(id, name, author, cat ,  location ,addr,  time ,  price);
				ofstream fout("book.txt");
				fout.close();
				for (i = 0; i < l; i++)
					a[i].write();
				system("cls");
				cout << "已修改此书！" << endl << endl;
				a[n].display();
			}
			else
				cout << "编号为 " << id << " 的书未找到！";

		}
	/**********************************************         删除图书         **/
		else if (choice == '4')
		{
			cout << "请输入要删除的图书的编号：";
	    	cin >> id;
			tempi2 = 1;
			fflush(stdin);
			int n, l = c.length();
			for (i = 0; i < l; i++)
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
				for (i = 0; i < l - 1; i++)
					if (i != n)
						a[i].write();
				system("cls");
				cout << "已删除此书！" << endl << endl;
				a[n].display();
			}
			else
				cout << "编号为" << id << " 的书未发现！.";
		}
	/************************************************/
		else
		{
			cout << "输入错误，请重新输入" << endl;
			system("pause");
		}

	} while (!tempi2);
	cout << endl;
	system("pause");


}
