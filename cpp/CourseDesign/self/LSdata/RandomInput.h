#ifndef RANDOMINPUT_H
#define RANDOMINPUT_H

#include<windows.h>
#include<ctime>
#include <bits/stdc++.h>

using namespace std;
//	         编号       书名      作者     分类号      位置     出版社    出版时间       单价    评论

class RandomInput
{
public:
	static string ChineseString(int len);//随机中文串
	static string DigitString(int len);//随机数字串
	static string UpperString(int len);//随机大写字母串
	static string LowerString(int len);//随机小写字母串
	static string Name();//返回随机姓名
	static string ISBN();//返回随机ISBN
	static string Publisher();//返回随机出版社
	static string Digit(int num);//返回该数字的字符串
	static string Date();//返回随机日期（年.月）
	static string EightAuthor(); //八个姓名
	static string SixPublish();  //六个出版社
	void PrintToBook(int);  //向文件输入
private:
    static string xingShi;  //姓氏
    static string sheng;  //地址
};

#endif // RANDOMINPUT_H
