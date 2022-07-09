#include"menu.h"
#include"header.h"
using namespace std;

Menu::Menu(){}
Menu::~Menu(){}
void Menu::LoginMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            图书管理系统         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1.管理员登录         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
void Menu::FirstMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            管理员您好           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 图书管理           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***            2 学生管理           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            3 设置管理           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
void Menu::BookMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              图书管理           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 显示图书           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***            2 添加书籍           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            3 修改书籍           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            4 删除书籍           ***" << endl;
   		cout <<"                  ***                                 ***" << endl;
   		cout <<"                  ***            5 查找书籍           ***" << endl;
   		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
void Menu::StudentMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              学生管理           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 更改信息           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***            2 查看信息           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            3 借阅管理           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            4 增加学生           ***" << endl;
   		cout <<"                  ***                                 ***" << endl;
   		cout <<"                  ***            5 删除学生           ***" << endl;
   		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
void Menu::SetMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              设置管理           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 系统管理           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***           2 管理员管理          ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***         3 登录/注册管理         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
            cout <<"                  ***************************************" << endl;
}
void Menu::ShowBookMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              显示图书           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***           1 显示基本信息        ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***           2 显示用户评论        ***" << endl;
		cout <<"                  ***                                 ***" << endl;
            cout <<"                  ***************************************" << endl;
}
void Menu::BorrowedMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              借阅管理           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***           1 查看借阅书籍        ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***             2 提醒还书          ***" << endl;
		cout <<"                  ***                                 ***" << endl;
            cout <<"                  ***************************************" << endl;
}
void Menu::SystemMenu()
{
      fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***              系统管理           ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 开闭馆时间         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***            2 注意事项           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            3 推荐书籍           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            4 财务管理           ***" << endl;
            cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
void Menu::adminMenu()
{
            fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***             管理员管理          ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 增加管理员         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
 		cout <<"                  ***            2 删除管理员         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***        3 查看管理员信息         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***        4 修改管理员信息         ***" << endl;
            cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
void Menu::LoReMenu()
{
      fflush(stdin);//清空输入缓冲区
		system("cls"); //清屏

		cout << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***             管理员管理          ***" << endl;
		cout <<"                  ***************************************" << endl;
		cout <<"                  ***            请选择功能：         ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***            1 密码管理           ***" << endl;
		cout <<"                  ***                                 ***" << endl;
		cout <<"                  ***************************************" << endl;
}
