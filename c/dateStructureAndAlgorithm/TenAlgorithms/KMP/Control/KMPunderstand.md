##1
```java
1.不把next[]看作存储部分匹配值的数组,而是存储当子串和主串不匹配时,子串需要移动到什么位置
2.i指向主串T[],j指向子串P[],k即是当T[i]!==P[j]时，j重新被赋予的值(j重新指向的位置)
        所以子串中每一个字符都需要有当其与主串对应字符不匹配时，j重新指向的位置k。用next[]数组存储---next[j]=k,
        所以现在重点是求得每一个j对应的k
```
##2
![img.png](img.png)
![img_1.png](img_1.png)
```java
当匹配失败时，j要移动的下一个位置k。存在着这样的性质：最前面的k个字符和j之前的最后k个字符是一样的。
```
![img_2.png](img_2.png)
```java
弄明白了这个就应该可能明白为什么可以直接将j移动到k位置了。
        当T[i] != P[j]时
        有T[i-j ~ i-1] == P[0 ~ j-1]     //不匹配字符之前的匹配字符们
        由P[0 ~ k-1] == P[j-k ~ j-1]
        必然：T[i-k ~ i-1] == P[0 ~ k-1]
```
##3
```java
始终记住一点，next[j]的值（也就是k）表示，当P[j] != T[i]时，j指针的下一步移动位置。

public static int[] getNext(String ps) {
    char[] p = ps.toCharArray();
    int[] next = new int[p.length];
    next[0] = -1;
    int j = 0;
    int k = -1;
    while (j < p.length - 1) {
       if (k == -1 || p[j] == p[k]) {
           next[++j] = ++k;
       } else {
           k = next[k];
       }
    }
    return next;
}
```
###3.1   next[0] = -1
![img_3.png](img_3.png)
```java
像上图这种情况，j已经在最左边了，不可能再移动了，这时候要应该是i指针后移。所以在代码中才会有next[0] = -1;
这是初始化。
j=0 k=-1
next[0] = -1
```
###3.2  j=1
![img_4.png](img_4.png)
```java
j指针一定是后移到0位置的。因为它前面也就只有这一个位置了~~~
j=1 k=0
next[1] = 0
```
###3.3 P[k] == P[j]
![img_5.png](img_5.png)
```java
P[k] == P[j]时回想这句话：
        当匹配失败时，j要移动的下一个位置k。存在着这样的性质：最前面的k个字符和j之前的最后k个字符是一样的。
        即当P[k] == P[j]时可以扩大k一步即k++;也就是k+1;
        那么k+1应该对应next[谁]呢？
        其实是next[j+1]
        即：
当P[k] == P[j]时，
有next[j+1] == next[j] + 1
        证明：
因为在P[j]之前已经有P[0 ~ k-1] == p[j-k ~ j-1]。（next[j] == k）
这时候现有P[k] == P[j]，我们是不是可以得到P[0 ~ k-1] + P[k] == p[j-k ~ j-1] + P[j]。 (扩大相同前缀后缀的长度)
即：P[0 ~ k] == P[j-k ~ j]，即next[j+1] == k + 1 == next[j] + 1。
```
###3.4 P[k] != P[j]
![img_6.png](img_6.png)
```java
k = next[k]   扩大不了相同前缀后缀的长度了
        像上边的例子，我们已经不可能找到与[ A，B，A，B ]这个最长的后缀串相同的前缀字符串了，但我们还是可能找到[ A，B ]、[ B ]这样的前缀串的
```
![img_7.png](img_7.png)
```java
k=C时 next[k]=B
因为C前的A=B前的A
```
###有了next数组之后就一切好办了，我们可以动手写KMP算法了：
```java
public static int KMP(String ts, String ps) {
    char[] t = ts.toCharArray();
    char[] p = ps.toCharArray();
    int i = 0; // 主串的位置
    int j = 0; // 模式串的位置
    int[] next = getNext(ps);
    while (i < t.length && j < p.length) {
        if (j == -1 || t[i] == p[j]) { // 当j为-1时，要移动的是i，当然j也要归0
           i++;
           j++;
       } else {
           // i不需要回溯了
           // i = i - j + 1;
           j = next[j]; // j回到指定位置
       }
    }
    if (j == p.length) {
       return i - j;
    } else {
       return -1;
    }
}
```