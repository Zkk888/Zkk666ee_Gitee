```java

#include <iostream>
using namespace std;

class CAR
{
protected:
double speed;
public:
CAR(){}
CAR(double speed):speed(speed)
{
cout<<"创建汽车("<<speed<<"公里/小时)"<<endl;
}
virtual void Show() const           //虚函数的作用
{
cout<<"汽车: "<<speed<<"公里/小时"<<endl;
}
};
class BUS:virtual public CAR
{
protected:
int seat;
public:
BUS(){}
BUS(double speed,int seat):CAR(speed),seat(seat)
{
cout<<"创建客车("<<seat<<"人)"<<endl;
}
void Show() const
{
cout<<"客车: "<<speed<<"公里/小时, "<<seat<<"人"<<endl;
}

};

class TRUCK:virtual public CAR
{
protected:
double load;
public:
TRUCK(){}
TRUCK(double speed,double load):CAR(speed),load(load)
{
cout<<"创建货车("<<load<<"吨)"<<endl;
}
void Show() const
{
cout<<"货车: "<<speed<<"公里/小时, "<<load<<"吨"<<endl;
}

};

class VAN:public BUS,public TRUCK
{
public:
VAN(){}
VAN(double speed,int seat,double load):BUS(speed,seat),TRUCK(speed,load),CAR(speed)   //多个参数都要初始化
{
cout<<"创建客货两用车"<<endl;
}
VAN(const VAN&a){}
void Show() const
{
cout<<"客货两用车: "<<speed<<"公里/小时, "<<seat<<"人, "<<load<<"吨"<<endl;
}

};


void Test(const CAR &x)  //对象是const类型  //虚函数的作用
{
x.Show();  //虚基类的作用体现
}


int main()
{
VAN a(80.5, 6, 1.2);
Test(a);    //虚函数的作用
return 0;
}
```
