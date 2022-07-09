## 常用排序算法
```java
/*
	merge算法 容器元素合并，并存储到另一容器中
	@param beg1 容器1开始迭代器
	@param end1 容器1结束迭代器
	@param beg2 容器2开始迭代器
	@param end2 容器2结束迭代器
	@param dest  目标容器开始迭代器
*/
merge(iterator beg1, iterator end1, iterator beg2, iterator end2, iterator dest)
/*
	sort算法 容器元素排序
	注意:两个容器必须是有序的
	@param beg 容器1开始迭代器
	@param end 容器1结束迭代器
	@param _callback 回调函数或者谓词(返回bool类型的函数对象)
*/
sort(iterator beg, iterator end, _callback)
/*
	sort算法 对指定范围内的元素随机调整次序
	@param beg 容器开始迭代器
	@param end 容器结束迭代器
*/
random_shuffle(iterator beg, iterator end)
/*
	reverse算法 反转指定范围的元素
	@param beg 容器开始迭代器
	@param end 容器结束迭代器
*/
reverse(iterator beg, iterator end)
```
###sort()
```java
sort(首元素地址，末元素地址的下一个地址，比较函数）
其中，前两个参数为必填项，最后一个参数是选填项，如果不填最后一项，sort函数默认进行递增排序。
#include <bits/stdc++.h>
using namespace std;
int main(){
    int a[5]={5,3,1,4,2};
    sort(a,a+5);//注意第二个参数
    for(int i=0;i<5;i++)
        cout<<a[i]<<' ';
    return 0;
}
        输出为：1 2 3 4 5

上例是以int型为例，double,char型用法与其相同。（char型默认按字典序排序）
下面来讨论cmp函数的使用场景和用法。
在我们想自定义排序顺序（从大到小或者从小到大）或者给结构体里的元素排序时，我们不可避免地会用到cmp函数，
        下面给出编写sort()函数的代码：（以int型元素为例，double和char同理）
        降序排序的cmp函数：
bool cmp(int a,int b)
{
     return a>b;//这里可理解为如果a大于b,就把a放在b前面
}
        升序排序的cmp函数：
bool cmp(int a,int b)
{
     return a<b;
}

#include <bits/stdc++.h>
using namespace std;
bool cmp(int a,int b)
{
     return a>b;
}
int main(){
    int a[5]={5,3,1,4,2};
    sort(a,a+5,cmp);
    for(int i=0;i<5;i++)
        cout<<a[i]<<' ';
    return 0;
}
输出为：5 4 3 2 1
最后，cmp函数可以指定结构体里的特定元素进行排序；sort函数也可以应用在vector、deque、string容器中
```