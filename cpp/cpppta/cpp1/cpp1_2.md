```java
输出数与索引：
    1：定义两个数组，一个索引数组，一个数数组
    2：覆盖思想--设置一个被覆盖的初值
             --不断覆盖，且设置一个count=0;count++
输入0后退出循环：
    1.是一个一个录入，所以在第一个数输入后判定（完美）
        即ID==0退出条件
```
```java
1：定义两个数组，一个索引数组，一个数数组
#include<iostream>
using namespace std;

class Date
{
public:
      int year;
      int month;
      int day;
public:
      Date(){}
      Date(int year,int month,int day):year(year),month(month),day(day){}
};

class Time
{
public:
      int hour;
      int minute;
      int second;
public:
      Time(){}
      Time(int hour,int minute,int second):hour(hour),minute(minute),second(second){}
};
class Schedule:public Date,public Time
{
protected:
      int ID;
public:
      Schedule(){}
      Schedule(int ID,int year,int month,int day,int hour,int minute,int second):Date(year,month,day),Time(hour,minute,second),ID(ID){}
      bool operator < (const Schedule&s2);
};
bool Schedule::operator<(const Schedule&s2)   //双冒号
{
      if(year<s2.year){
            return true;  //直接退出函数

      }else if(year>s2.year){
            return false;
      }else if(year==s2.year&&month<s2.month){
            return true;
      }else if(year==s2.year&&month>s2.month){
            return false;
      }else if(year==s2.year&&month==s2.month&&day<s2.day){
            return true;
      }else if(year==s2.year&&month==s2.month&&day>s2.day){
            return false;
      }else if(year==s2.year&&month==s2.month&&day==s2.day&&hour<s2.hour){
            return true;
      }else if(year==s2.year&&month==s2.month&&day==s2.day&&hour>s2.hour){
            return false;
      }else if(year==s2.year&&month==s2.month&&day==s2.day&&hour==s2.hour&&minute<s2.minute){
            return true;
      }else if(year==s2.year&&month==s2.month&&day==s2.day&&hour==s2.hour&&minute>s2.minute){
            return false;
      }else if(year==s2.year&&month==s2.month&&day==s2.day&&hour==s2.hour&&minute==s2.minute&&second<s2.second){
            return true;
      }else if(year==s2.year&&month==s2.month&&day==s2.day&&hour==s2.hour&&minute==s2.minute&&second>=s2.second){
            return false;
      }
}
int main()
{
      int a,b,c,d,e,f,g;
      char aa,bb,cc,dd;
      int count = 0;
      int i,j;
      Schedule sche[50];
      while(1){
                  cin>>a;
                  if(a==0){
                        break;                   //设置输入0后退出，是一个一个字符录入
                  }
                  cin>>b>>aa>>c>>bb>>d>>e>>cc>>f>>dd>>g;
                  sche[count] = Schedule(a,b,c,d,e,f,g);
                  count++;
            }
      int tt[count];
      for(i=0;i<count;i++){
            tt[i]=i+1;
      }
      for( i=0;i<count-1;i++){
            for(j=0;j<count-1-i;j++){
                  if(sche[j+1]<sche[j]){  //相等的时候不能为true,否则会执行调换一次
                        Schedule tmp;
                        int ttemp;
                        ttemp=tt[j];
                        tt[j]=tt[j+1];
                        tt[j+1]=ttemp;
                        tmp=sche[j];
                        sche[j] = sche[j+1];
                        sche[j+1]= tmp;
                        }
            }
      }
      if(count!=0){
            cout<<"The urgent schedule is No."<<tt[0]<<": "<<sche[0].year<<"/"<<sche[0].month<<"/"<<sche[0].day<<" "<<sche[0].hour<<":"<<sche[0].minute<<":"<<sche[0].second;
      }

}
```
***
```java
 2：覆盖思想--设置一个被覆盖的初值
             --不断覆盖，且设置一个count=0;count++
        #include<iostream>
using namespace std;

class Date
{
    public:
    int year;
    int month;
    int day;
    public:
    Date(){}
    Date(int year,int month,int day):year(year),month(month),day(day){}
};

class Time
{
    public:
    int hour;
    int minute;
    int second;
    public:
    Time(){}
    Time(int hour,int minute,int second):hour(hour),minute(minute),second(second){}
};
class Schedule:public Date,public Time
        {
protected:
        int ID;
public:
        Schedule(){}
        Schedule(int ID,int year,int month,int day,int hour,int minute,int second):Date(year,month,day),Time(hour,minute,second),ID(ID){}
        bool operator < (const Schedule&s2);
        };
        bool Schedule::operator<(const Schedule&s2)   //双冒号
        {
        if(year<s2.year)
        return 1;
        else if(year>s2.year)
        return 0;
        else{
        if(month<s2.month)
        return 1;
        else if(month>s2.month)
        return 0;
        else{
        if(day<s2.day)
        return 1;
        else if(day>s2.day)
        return 0;
        else {
        if(hour<s2.hour)
        return 1;
        else if(hour>s2.hour)
        return 0;
        else{
        if(minute<s2.minute)
        return 1;
        else if(minute>s2.minute)
        return 0;
        else {
        if(second<s2.second)
        return 1;
        else
        return 0;
        }
        }
        }
        }
        }
        }
        int main()
        {
        int a,b,c,d,e,f,g;
        char aa,bb,cc,dd;
        Schedule schetmp(0,9999,9999,9999,999,999,999);
        int count = 0;
        while(1){
        cin>>a;
        if(a==0){
        break;                   //设置输入0后退出，是一个一个字符录入
        }
        cin>>b>>aa>>c>>bb>>d>>e>>cc>>f>>dd>>g;
        Schedule sche(a,b,c,d,e,f,g);
        if(sche<schetmp){
        schetmp = sche;
        }
        count++;
        }
        cout<<"The urgent schedule is No."<<count<<": "<<schetmp.year<<"/"<<schetmp.month<<"/"<<schetmp.day<<" "<<schetmp.hour<<":"<<schetmp.minute<<":"<<schetmp.second;
        }




```