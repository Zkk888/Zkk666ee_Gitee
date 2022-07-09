##KMP算法(Knuth-Morris-Pratt)
###暴力匹配BF(brute force)
```java
如果用暴力匹配的思路，并假设现在 str1 匹配到 i 位置，子串 str2 匹配到 j 位置，则有: 
        1) 如果当前字符匹配成功（即 str1[i] == str2[j]），则 i++，j++，继续匹配下一个字符 
        2) 如果失配（即 str1[i]! = str2[j]），令 i = i - (j - 1)，j = 0。相当于每次匹配失败时，i 回溯，j 被置为 0。 
        3) 用暴力方法解决的话就会有大量的回溯，每次只移动一位，若是不匹配，移动到下一位接着判断，浪费了大量 的时间。(不可行!) 
        4) 暴力匹配算法实现
```
###代码
```java
#include <string.h>
#include <stdio.h>
//BF算法

int BF(char s1[20], char s2[20], int pos)
{
    int i = pos;//初始化位置记录变量 
    int j = 0;
    while(i < strlen(s1) && j < strlen(s2))//若i和j都大于字符串的长度就结束循环
    {
        if(s1[i] == s2[j])                   
        {
            i++;
            j++;
        }
        else//匹配失败时回溯 
        {
            i = i - j + 1;//被匹配字符串右移1 
            j = 0;//匹配字符串初始化下标值 
        }
    }
    if(j >= strlen(s2))//联合上面的while进行对比 
        return i - strlen(s2); //返回的是第一次匹配到的字符的下标值 
    return 0;
}
int main()
{
    char s1[20] = "abcdabcdefg";
    char s2[20] = "abcde";
    int pos;
    scanf("%d",&pos); //输入s1开始匹配的下标值
    printf("%d",BF(s1, s2, pos));//传入两个字符串及需要查找的s1开始匹配的下标值
    return 0;
}




//============================================================================
int ViolentMatch(char* s, char* p)  
{  
    int sLen = strlen(s);  
    int pLen = strlen(p);  
  
    int i = 0;  
    int j = 0;  
    while (i < sLen && j < pLen)  
    {  
        if (s[i] == p[j])  
        {  
            //①如果当前字符匹配成功（即S[i] == P[j]），则i++，j++      
            i++;  
            j++;  
        }  
        else  
        {  
            //②如果失配（即S[i]! = P[j]），令i = i - (j - 1)，j = 0      
            i = i - j + 1;  
            j = 0;  
        }  
    }  
    //匹配成功，返回模式串p在文本串s中的位置，否则返回-1  
    if (j == pLen)  
        return i - j;  
    else  
        return -1;  
}  
```
![img_3.png](img_3.png)
###KMP算法
```java
6.这时候，想到的是继续遍历 Str1 的下一个字符，重复第 1 步。
        (其实是很不明智的，因为此时 BCD 已经比较过了， 没有必要再做重复的工作，
        一个基本事实是，当空格与 D 不匹配时，你其实知道前面六个字符是”ABCDAB”。 
        KMP 算法的想法是，设法利用这个已知信息，不要把”搜索位置”移回已经比较过的位置，继续把它向后移，
        这样就提高了效率。)
```
![img_4.png](img_4.png)
```java
##2的意思是ABCDAB这个部分串的部分匹配值是2
```
***
```java
8.已知空格与 D 不匹配时，前面六个字符”ABCDAB”是匹配的。
        查表可知，最后一个匹配字符 B 对应的”部分 匹配值”为 2，因此按照下面的公式算出向后移动的位数：
        
        !!!移动位数 = 已匹配的字符数 - 对应的部分匹配值!!!
 
            1.因为 6 - 2 等于 4，所以将搜索词向后移动 4 位。
            2 .因为空格与Ｃ不匹配，搜索词还要继续往后移。这时，已匹配的字符数为 2（”AB”），对应的”部分匹配值” 为 0。所以，移动位数 = 2 - 0，结果为 2，于是将搜索词向后移 2 位。
```
![img_5.png](img_5.png)
![img_6.png](img_6.png)
***
![img_7.png](img_7.png)
```java
!!!!!!重点理解这个图！！！！！！！！！！！！！
求长度为i的部分串的部分匹配值依赖于长度为i-1的部分串的部分匹配值
```
###《部分匹配表》
```java
“部分匹配值”就是”前缀”和”后缀”的最长的共有元素的长度。以”ABCDABD”为例:
        －”A”的前缀和后缀都为空集，共有元素的长度为 0； 
        －”AB”的前缀为[A]，后缀为[B]，共有元素的长度为 0； 
        －”ABC”的前缀为[A, AB]，后缀为[BC, C]，共有元素的长度 0； 
        －”ABCD”的前缀为[A, AB, ABC]，后缀为[BCD, CD, D]，共有元素的长度为 0； 
        －”ABCDA”的前缀为[A, AB, ABC, ABCD]，后缀为[BCDA, CDA, DA, A]，共有元素为”A”，长度为 1； 
        －”ABCDAB”的前缀为[A, AB, ABC, ABCD, ABCDA]，后缀为[BCDAB, CDAB, DAB, AB, B]，共有元素为”AB”， 长度为 2； 
        －”ABCDABD”的前缀为[A, AB, ABC, ABCD, ABCDA, ABCDAB]，后缀为[BCDABD, CDABD, DABD, ABD, BD, D]，共有元素的长度为 0。
```
###本质
```java
4.”部分匹配”的实质是，有时候，字符串头部和尾部会有重复。
        比如，”ABCDAB”之中有两个”AB”，那么 它的”部分匹配值”就是 2（”AB”的长度）。
        搜索词移动的时候，第一个”AB”向后移动 4 位（已匹配的字符数长度- 部分匹配值），就可以来到第二个”AB”的位置。
```
###代码
####重点
![img_9.png](img_9.png)
```java
1.重点是如何用算法实现前缀后缀的比较
2.算法核心:看图
```
```java
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

#define ERROR 0;
#define TRUE 1;
//初始化数据
int InitData(char **source,char **target,int **value){

    char ch;
    int i = 0;

    (*source) = (char *)malloc(sizeof(char) *100);
    (*target) = (char *)malloc(sizeof(char) *100);
    (*value) = (int *)malloc(sizeof(int) *100);


    if(!(*source) || !(*target) || !(*value))return ERROR;

    printf("请输入要输入源字符串,以#结束:\n");

    while((ch = getchar())!='#'){

        (*source)[i++] = ch;
        (*source)[i] = '\0'; //会有覆盖！理解
    }
    getchar();  //抵消缓冲

    i = 0;  //重置
    printf("请输入要匹配的字符串,以#结束:\n");

    while((ch = getchar())!='#'){
        (*target)[i++] = ch;
        (*target)[i] = '\0';//会有覆盖！理解
    }

    //初始化value数组
    for(i = 0; i < 100;i++){
        (*value)[i] = 0;
    }
    return TRUE;
}
```
![img_8.png](img_8.png)
```java
//=======================================看我画的图！！！完美理解！！！！=======================================
//得出target中的匹配值
int GetValue(char * target, int *value){  

    char *head,*tail;
    int temp;
    //ABCDABD
    //ABCDAB
    int i = 1,j = 0;
    head = (char *)malloc(sizeof(char) *100);
    tail = (char *)malloc(sizeof(char) *100);
    if(!head || !tail)return ERROR;

    for(i = 1;i<strlen(target);i++){  //从头到尾

        j = 0;
        //每一次都将数组复制到两个临时数组上
        while(target[j]!='\0'){  //复制到临时数组
            head[j] = target[j];
            tail[j] = target[j];
            j++;
            head[j]='\0';
            tail[j] = '\0';
        }
        //控制临时数组的长度(tail永远比head多一个,因为自己和自己不比较)
        head[i] = '\0';
        tail[i+1] = '\0';
        //最核心
        //保证了图中说的,A3和A2相等所以不必比较A3和A1
        // 先得出B和A3不相等所以才比较B和A2
        //-------------------------------------------------
        for(j = 0;j<i;j++){
            if(strcmp(head,tail+1+j)==0){  //比较
                value[i] = strlen(head);
                break;
            }
            temp = strlen(head) - 1;
            head[temp] = '\0';
        }
        //--------------------------------------------------
    }
}

//=======================================看我画的图！！！完美理解！！！！=======================================

//KMP处理过程
int KMP(char *source,char *target,int *value){

    int i = 0,j = 0;

    while(i < strlen(source)){  //不回溯，source走到尾

        if(source[i] == target[j] && j<strlen(target)){
            i++;
            j++;
        }else if(j>=strlen(target)){
            printf("找到...");
            return TRUE;

        }else if(source[i]!=target[j]){
            if(j==0){
                j=0;
                i++;
            }else{
        // KMP 算法核心点, 可以验证... 
        //代码中的部分匹配表的应用,与算法解释的不一样
                j =  value[j-1];
            }
        }
    }
    if(i >=strlen(source) && j>=strlen(target))printf("找到...");
    else printf("未找到...");
    return ERROR;
}
int main(){
    char *source,*target; //source源字符串，target要匹配的字符串
    int *value;  //存放匹配值
    int i = 0;

    InitData(&source,&target,&value);  //初始化字符串
    GetValue(target,value);
    KMP(source,target,value);
}
```
####算法
```java
1.利用部分匹配表
2.部分匹配值的求解是计算部分字符串的前缀后缀匹配程度
```
####代码
```java
1.计算部分字符串的前缀后缀匹配程度有巧妙的算法
2.计算长度为i部分字符串的部分匹配值：看图，利用已经计算的i-1长度部分字符串的部分匹配值
```