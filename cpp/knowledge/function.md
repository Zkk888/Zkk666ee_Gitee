###C++中rand()函数的用法
```java
1、rand()不需要参数，它会返回一个从0到最大随机数的任意整数，最大随机数的大小通常是固定的一个大整数。
2、如果你要产生0~99这100个整数中的一个随机整数，可以表达为：int num = rand() % 100;
        这样，num的值就是一个0~99中的一个随机数了。
3、如果要产生1~100，则是这样：int num = rand() % 100 + 1;
4、总结来说，可以表示为：int num = rand() % n +a;
        其中的a是起始值，n-1+a是终止值，n是整数的范围。
5、一般性：rand() % (b-a+1)+ a ;    就表示  a~b 之间的一个随机整数。
6、若要产生0~1之间的小数，则可以先取得0~10的整数，然后均除以10即可得到“随机到十分位”的10个随机小数。
        若要得到“随机到百分位”的随机小数，则需要先得到0~100的10个整数，然后均除以100，其它情况依 此类推。
```
```java
函数名:   srand   
  功   能:   初始化随机数发生器   
  用   法:   void srand(unsigned  int  seed);  
  所在头文件： stdlib.h  
  函数说明：
               srand()用来设置rand()产生随机数时的随机数种子。
               参数seed必须是个整数，通常可以利用time(0)的返回值或NULL来当做seed。
               如果每次seed都设相同值，rand()所产生的随机数值每次就会一样。
  程序例: 
        
#include <iostream>  
using namespace std;  
#include   <stdlib.h>      
#include   <time.h>   
#define MIN 0    //随机数产生的范围      
#define MAX 99  
  
int main()     
{   
    int i;   
    srand((unsigned)time(NULL));  
    cout<<"Ten random numbers from "<<MIN<<  
          " to "<<MAX<<" :/n"<<endl;     
    for(i=0; i<10; i++)          //产生随机数  
    {  
        cout<<MIN + rand() % (MAX + MIN - 1)<<"/t";   
    }  
    cout<<endl;  
    return   0;     
}   
```