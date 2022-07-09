##快速排序
![img.png](img.png)
![img_1.png](img_1.png)
![img_2.png](img_2.png)
###思想
```java
是对冒泡排序的一种改进
        通过一趟排序将要排序的数据分割成独立的两部分，其中一部分的所有数据都比另外一部分的所有数据都要小，
        然后再按此方法对这两部分数据分别进行快速排序，整个排序过程可以递归进行，以此达到整个数据变成有序序列。
```
###算法
```java
设要排序的数组是A[0]……A[N-1]，首先任意选取一个数据（通常选用数组的第一个数）作为关键数据，然后将所有比它小的数都放到它前面，所有比它大的数都放到它后面，这个过程称为一趟快速排序。值得注意的是，快速排序不是一种稳定的排序算法，也就是说，多个相同的值的相对位置也许会在算法结束时产生变动。
一趟快速排序的算法是：
1）设置两个变量i、j，排序开始的时候：i=0，j=N-1；
2）以第一个数组元素作为关键数据，赋值给key，即key=A[0]；
3）从j开始向前搜索，即由后开始向前搜索 j--，找到第一个小于key的值A[j]，将A[j]和A[i]互换；
4）从i开始向后搜索，即由前开始向后搜索 i++，找到第一个大于key的A[i]，将A[i]和A[j]互换；
        //3) 4)这两步完了相当于把单个小于key和大于key的值放在了key两边
5）重复第3、4步，直到i=j； (3,4步中，没找到符合条件的值，即3中A[j]不小于key,4中A[i]不大于key的时候改变j、i的值，使得j=j-1，i=i+1，直至找到为止。找到符合条件的值，进行交换的时候i，j指针位置不变。另外，i==j这一过程一定正好是 i++或 j--完成的时候，此时令循环结束）。
```
###代码
```java
//快速排序（我把它做成了一个小程序，大家复制下来运行） 
//感谢百度百科，本程序借鉴了一下 
#include<stdio.h>
#include<string.h>    //字符串头文件 
int a[1000001];     //在主函数外面定义数组可以大一点（很多很多） 
void kuaisu_sheng(int left,int right)
{
    if(left>=right)  //如果左边索引大于或者等于右边的索引就代表已经整理完成一个组了
        return ;
    int i=left;     //将区间记录下来 
    int j=right;
    int key=a[i];    //记录参考值 
        
    while(i<j)   //控制在当组内寻找一遍
    {
        while(i<j&&key<=a[j])  {
            j--;    //向前寻找
        } //而寻找结束的条件就是，1，找到一个小于或者大于key的数（大于或小于取决于你想升序还是降序）2，没有符合条件1的，并且i与j的大小没有反转 
       //赋值就行
        a[i]=a[j];  //这时a[i]在右边,a[j]往右边扔     
        //找到一个这样的数后就把它赋给前面的被拿走的i的值（如果第一次循环且key是a[left]，那么就是给key）
        
        while(i<j&&key>=a[i])   {
                i++;
        }//这是i在当组内向前寻找，同上，不过注意与key的大小关系停止循环和上面相反，因为排序思想是把数往两边扔，所以左右两边的数大小与key的关系相反
        //赋值就行
        a[j]=a[i];  //这时a[j]在左边,a[i]往左边扔
    }
    
   //关键
    a[i]=key;    //递归用,和折半插入排序最后插入到a[low]一样！！！！！！
    //就是把原来的key赋值给中间(前面已经赋值过两次,j--，比key小的a[j]赋值给了key所在的a[i] ,i++,比key大的a[i]赋值给了a[j]),正好没了key，再把key赋值给a[i]
    //当在当组内找完一遍以后就把中间数key回归
        //两大次递归
    kuaisu_sheng(left,i-1);     //最后用同样的方式对分出来的左边的小组进行同上的做法
    kuaisu_sheng(i+1,right);    //用同样的方式对分出来的右边的小组进行同上的做法
                               //当然最后可能会出现很多分左右，直到每一组的i = j 为止
}
void kuaisu_jiang(int left,int right)
{
    if(left>=right)
        return ;
    int i=left;
    int j=right;
    int key=a[i]; 
    while(i<j)  
    {
        while(i<j&&key>=a[j])   //顺序这里改 
            j--;    
        a[i]=a[j];    
        while(i<j&&key<=a[i])   //还有这里（不清楚怎么改可以对照上面升序的函数） 
        i++;
        a[j]=a[i];
    }
    a[i]=key;              
    kuaisu_jiang(left,i-1);
    kuaisu_jiang(i+1,right);
}
int main()
{
    int n,m,i,choice;
    printf("快速排序小程序(By STY)\n\n");
    printf("升序还是降序\n");
    printf("升序选“1 ”\n");
    printf("降序选“2 ”\n");
    printf("请输入:(1~2)\n");
    printf("退出请按“Ctrl+Z ”(在键盘上)，并按回车，谢谢使用！\n");
    while(scanf("%d",&choice)!=EOF)
    {
        memset(a,0,sizeof(a));    //清空数组 
        printf("请输入要排序的数字个数:\n");
        scanf("%d",&n);
        printf("请输入%d个数字:\n",n); 
        if(choice==1)
        {
            for(int ii=0;ii<n;ii++)
                scanf("%d",&a[ii]);
            kuaisu_sheng(0,n);    //引用函数 
            printf("结果：\n");
            for(i=1;i<n;i++)      //循环输出 
                printf("%d ",a[i]);
            printf("%d(升序)\n\n\n\n",a[i]);
        }
        else if(choice==2)
        {
            for(int ii=0;ii<n;ii++)
                scanf("%d",&a[ii]);
            kuaisu_jiang(0,n);
            printf("结果：\n");
            for(i=0;i<n-1;i++)
                printf("%d ",a[i]);
            printf("%d(降序)\n\n\n\n",a[i]);
        }
        else
            printf("开玩笑吧!\n");

        printf("快速排序小程序(By STY)\n\n");
        printf("升序还是降序\n");
        printf("升序选“1”\n");
        printf("降序选“2”\n");
        printf("请输入:(1~2)\n");
        printf("退出请按“Ctrl+Z”(在键盘上)，并按回车，谢谢使用！\n");      
    }
    return 0;   
}
//ENDING
```
