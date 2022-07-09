#ifndef MAIN_H_INCLUDED
#define MAIN_H_INCLUDED
#include<iostream>
#include<string>
#include<vector>
#include"book.h"
#include"student.h"
#include <iomanip>
#include<cstdlib>
using namespace std;




void initialize();  //初始化信息列表
bool is_administrator();   //管理员密码判断
bool is_student(int *n);    //学生密码判断
void menu1();      //登录界面
void menu2();       //管理员菜单
void menu3();      //学生菜单
void wrong_input();   //如果输入错误，重新输入
void mag_book();     //图书管理
void mag_student();   //学生管理
void show_book_list();     //图书信息
void show_student_list();    //展示学生信息
void give_mark();          //给出评价
void change_password();   //修改密码
void choose_book(int n);    //选择书籍
void my_book(int n);       //已经借下的书籍
void check_info(int n);     //学生端修改个人信息

void can_open(Book a);         //辅助
void can_open(Student a);     //辅助

bool is_same_student_name(string n);     //判断是否重复
bool is_same_student_tele(string n);      //判断是否重复
bool is_same_student_addr(string n);     //判断是否重复
bool is_same_book_name(string n);       //判断是否重复
bool is_same_book_id(string n);         //判断是否重复

void showbookh();                  //展示学生信息


#endif // MAIN_H_INCLUDED

