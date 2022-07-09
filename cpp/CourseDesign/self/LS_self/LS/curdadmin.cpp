#include"header.h"
#include"admin.h"
#include"curdadmin.h"


using namespace std;

CURDA::CURDA(){}
CURDA::~CURDA(){}
      int ai,anumber,aj;
	string atem;
	string aid, aname, apassword;
	char achoice;
	bool atempi = 0, atempi2 = 0;
void CURDA::readAdm()
{
      cout << "请输入管理员的账号、姓名进行查找！";
	    	cin >> atem;
			atempi2 = 1;
			fflush(stdin);
			for (ai = 1; ai < c.length()+1; ai++)
				a[ai].read(ai);

			for (ai = 1; ai < c.length()+1; ai++)
				if (atem == a[ai].get_Id()||atem == a[ai].get_Name())
				{
					system("cls");
				      c.showAdmin();
					a[ai].display();
					atempi = 1;
					system("pause");
				}

			if (!atempi)
				cout << "不能找到此管理员.";
				system("pause");
}
void CURDA::createAdm()
{
      cout << "请输入管理员的账号";
	    	cin >> aid;
			atempi2 = 1;
			fflush(stdin);
			for (ai = 1; ai < c.length()+1; ai++)
			{
				a[ai].read(ai);
				if (aid == a[ai].get_Id())
					atempi = 1;
			}
			if (atempi){
				cout << "已存在此账号管理员！";
				system("pause");
			}else
			{
    					cout << "请输入管理员的名字:";
                            cin >> aname;
						cout << "请输入密码:";
                            cin >> apassword;

				c.change(aid, aname, apassword);
                        c.write();
				system("cls");
				cout << "                   管理员已保存!." << endl << endl;
                        c.showAdmin();
				c.display();
				system("pause");
			}
}
void CURDA::updateAdm()
{
      cout << "请输入要修改的管理员的账号：";
	    	cin >> aid;
			atempi2 = 1;
			fflush(stdin);
			int l ,n        ;
			l = c.length();
			for (ai = 1; ai < l+1; ai++)
			{
				a[ai].read(ai);
				if (aid == a[ai].get_Id())
				{
					n = ai;
					atempi = 1;
				}
			}
			if (atempi)
			{

				cout << "账号修改为:";
				    cin >> aid;
				cout << "姓名修改为:";
					cin >> aname;
				cout << "密码修改为:";
					cin >> apassword;


				a[n].change(aid, aname, apassword);
				ofstream fout("admin.txt");
				fout.close();
				for (ai = 1; ai < l+1;ai++)
					a[ai].write();
				system("cls");
				cout << "已修改此管理员！" << endl << endl;
				a[n].display();
				system("pause");
			}
			else
				cout << "账号为 " << aid << " 的管理员未找到！";
				system("pause");
}
void CURDA::deleteAdm()
{
      {
      cout << "请输入要删除的管理员的账号：";
	    	cin >> aid;
	    	stringstream ss;
	    	ss << aid;
	    	ss >> anumber;
	    	if(anumber){
                              atempi2 = 1;
                              fflush(stdin);
                              int n, l = c.length();
                              for (ai = 1; ai < l+1; ai++)
                              {
                                    a[ai].read(ai);
                                    if (aid == a[ai].get_Id())
                                    {
                                          n = ai;
                                          atempi = 1;
                                    }
                              }
                              if (atempi)
                              {
                                    ofstream fout("admin.txt");
                                    fout.close();
                                    for (ai = 1; ai < l+1; ai++)
                                          if (ai != n)
                                                a[ai].write();
                                    system("cls");
                                    cout << "已删除此管理员！" << endl << endl;
                                    a[n].display();
                                    system("pause");
                              }
                              else{
                                    cout << "账号为" << aid << " 的管理员未发现！.";
                              system("pause");
                        }
	    	}else
		{
			cout << "输入错误，请重新输入" << endl;
			system("pause");
		}

	} while (!atempi2);
	cout << endl;
	//system("pause");
}
void CURDA::showbaForm()
{
      fflush(stdin);
      int n;
      int l = c.length();
      for (ai = 1; ai < l+1; ai++)
      {
            a[ai].read(ai);
      }
      for(ai = 1; ai<l+1 ; ai++){
            a[ai].display();
            }
            system("pause");
}
