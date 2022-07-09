##D&C分治算法
![img.png](img.png)
###分治算法的基本步骤
```java
分治法在每一层递归上都有三个步骤： 
        1) 分解：将原问题分解为若干个规模较小，相互独立，与原问题形式相同的子问题 
        2) 解决：若子问题规模较小而容易被解决则直接解，否则递归地解各个子问题
        3) 合并：将各个子问题的解合并为原问题的解
```
###分治算法最佳实践-汉诺塔(回想归并排序)
```java
汉诺塔游戏的演示和思路分析:
        1) 如果是有一个盘， A->C 如果我们有 n >= 2 情况，我们总是可以看做是两个盘 1.最下边的盘 2. 上面的盘 
        2) 先把 最上面的盘 A->B
        3) 把最下边的盘 A->C
        4) 把 B 塔的所有盘 从 B->C
```
###代码
```java
#include <stdio.h>
void hanoiTower(int num,char a,char b,char c)
{
      if(num==1){
            printf("第一个盘从%d -> %d",a,c);
      }else
      {
            hanoiTower(num-1,a,c,b);
            printf("第%d个盘从%d -> %d",num,a,c);
            hanoiTower(num-1,b,a,c);
      }
}
int main()
{
      hanoiTower(5, 'A', 'B', 'C');
      return 1;
}
```