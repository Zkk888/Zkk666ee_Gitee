##递归
###迷宫问题
```java
使用递归回溯来给小球找路
说明
1. map[8][7] 表示地图
2. i,j 表示从地图的哪个位置开始出发(1,1)
3. 如果小球能到map[6][5] 位置，则说明通路找到.
4. 约定： 当map[i][j] 为0 表示该点没有走过当为1 表示墙； 2 表示通路可以走； 3 表示该点已经走过，但是走不通
5. 在走迷宫时，需要确定一个策略(方法) 上->右->下->左, 如果该点走不通，再回溯


#include <stdio.h>
#include <stdlib.h>
#include<stdbool.h>
bool setWay(int map[8][7],int i, int j)
{
            if(map[6][5]==2){
                  return true;
            }else
            {
                  if(map[i][j]==0){
                        map[i][j]=2;
                        if(setWay(map,i-1,j)){
                              return true;
                        }
                        if(setWay(map,i,j+1)){
                              return true;
                        }
                        if(setWay(map,i+1,j)){
                              return true;
                        }
                        if(setWay(map,i,j-1)){
                              return true;
                        }
                        //重点两个else,这个else是该点走不通，设为死路
                        else{
                              map[i][j]=3;
                        }
                        //重点两个else,这个else是往别的方向走，那个方向的点不是未走过的点，可能是2或者3或者是1
                        //如果这个else有map[i][j]=3;,会把已经走过设为2的点又设成3
                  }else{return false;}
            }
}

int main()
{
      bool p;
      int i,j;
      int map[8][7];
      for(i=0;i<8;i++){
            for(j=0;j<7;j++){
                  map[i][j]=0;
            }
      }
      for(i=0;i<7;i++){
            map[0][i]=1;
            map[7][i]=1;
      }
      for(i=0;i<8;i++){
            map[i][0]=1;
            map[i][6]=1;
      }
      map[3][1]=1;
      map[3][2]=1;
      map[2][2]=1;
      printf("地图的情况：\n");
      for(i=0;i<8;i++){
            for(j=0;j<7;j++){
                  printf("%d" , map[i][j]);
                  if(j%6==0&&j!=0){
                        printf("\n");
                  }
            }
      }
    p=setWay(map,1,1);
      printf("通过迷宫后地图的情况：\n");
      for(i=0;i<8;i++){
            for(j=0;j<7;j++){
                  printf("%d" , map[i][j]);
                  if(j%6==0&&j!=0){
                        printf("\n");
                  }
            }
      }
      return 0;

}



```
###八皇后问题
```java
在8×8 格的国际象棋上摆放八个皇后，使其不能互相攻击，即：任意两个皇后都不能处于同一行、同一列或同一斜线上，问有多少种摆法(92)。
第i+1个皇后放在第i+1行的arr[i]即j列
一维数组就可以完成:   arr[i]=j;
这样首先避免在同一行,而且只用一维数组不用二维数组更简单,一举两得
之后只要判断和之前放的皇后是否是同一列,或者同一斜线(所在列的差==所在行的差)

```
###c语言
```java
line 即表示当前皇后,又表示当前皇后所在行
p[9]中,p[0]存放成功摆放八皇后的次数        


#include <stdio.h>
#include <stdlib.h>
#include<stdbool.h>
#include<stdio.h>
        
//检查当前行上的皇后位子是否合理，是返回true
bool Check(int p[9],int line)
{
      int i;
    //当前行与前几行的皇后位子进行规则比较，判断当前行皇后位子是否合理
    for( i = 1;i < line;i++)
    {
        //在同一列或在对角线上，返回false
        if(p[line] == p[i] || abs(p[i] - p[line]) == abs(i-line))
            return false;
    }
    return true;
}
void QueesRun(int p[9],int line,int length)
{
      int i;
    p[line] = 1;//每行皇后都是从第一列开始
    for( i=1;i<=length;i++)
    {
        if(Check(p,line))
        {
            if(line == length)//如果已经到最底行，并且每行都满足，则加一
                p[0] =p[0]+1;
            else//进行下一行皇后选位
                QueesRun(p,line + 1,length);
        }
        if(p[line] == length)//当前行的8个位子已经全部试过，则将上一行皇后位子进行重新寻找
            return ;
        p[line]=p[line]+1;//当前行皇后的位子进行加
    }
}

int main()
{
    int p[9]={0};//9可以更改成其他数字N+1，就为N皇后了
    QueesRun(p,1,8);
    printf("%d", p[0]);
    return 0;
}
```
###c++
```java
//检查当前行上的皇后位子是否合理，是返回true
bool Check(vector<int>&p,int line)
{
    //当前行与前几行的皇后位子进行规则比较，判断当前行皇后位子是否合理
    for(int i = 1;i < line;i++)
    {
        //在同一列或在对角线上，返回false
        if(p.at(line) == p.at(i) || abs(p.at(i) - p.at(line)) == abs(i-line))
            return false;
    }
    return true;
}
void QueesRun(vector<int>&p,int line,int length)
{
    p.at(line) = 1;//每行皇后初始位子都是从第一个开始
    for(int i=1;i<=length;i++)
    {
        if(Check(p,line))
        {
            if(line == length)//如果已经到最底行，并且每行都满足，则加一
                p.at(0) ++;
            else//进行下一行皇后选位
                QueesRun(p,line + 1,length);
        }
        if(p.at(line) == length)//当前行位子已经全部试过，则将上一行皇后位子进行重新寻找
            return ;
        p.at(line) ++;//当前行皇后的位子进行加
    }
}
 
int main(int argc, char const *argv[])
{
    vector<int> p;
    p.resize(9,0);    //9可以更改成其他数字N+1，就为N皇后了
    QueesRun(p,1,p.size() - 1);
    cout << "总共有：" << p.at(0) << endl;
    return 0;
}
```