##弗洛伊德算法
###弗洛伊德(Floyd)算法介绍
```java
        1) 和 Dijkstra 算法一样，弗洛伊德(Floyd)算法也是一种用于寻找给定的加权图中顶点间最短路径的算法。该算法 名称以创始人之一、1978 年图灵奖获得者、斯坦福大学计算机科学系教授罗伯特·弗洛伊德命名 
                              //各个顶点
        2) 弗洛伊德算法(Floyd)计算图中各个顶点之间的最短路径 
        3) 迪杰斯特拉算法用于计算图中某一个顶点到其他顶点的最短路径。
```
###弗洛伊德(Floyd)算法图解分析
```java
        1) 设置顶点 vi 到顶点 vk 的最短路径已知为 Lik，(从邻接矩阵中得到)
        顶点 vk 到 vj 的最短路径已知为 Lkj，(从邻接矩阵中得到)
        顶点 vi 到 vj 的路径为 Lij(就是直接相连时的距离Lij,从邻接矩阵中得到)
            则 vi 到 vj 的最短路径为：min((Lik+Lkj),Lij)，
        vk 的取值为图中所有顶点，则可获得 vi 到 vj 的最短路径 
        2) 至于 vi 到 vk 的最短路径 Lik 或者 vk 到 vj 的最短路径 Lkj，是以同样的方式获得
```
![img.png](img.png)
###算法步骤：
```java
第一轮循环中，以 A(下标为：0)作为中间顶点【即把 A 作为中间顶点的所有情况都进行遍历, 就会得到更新距离表 和 前驱关系】， 距离表和前驱关系更新为
        (前驱表存放类似中间节点)
```
![img_1.png](img_1.png)
####分析
```java
                //中间顶点
        1) 以 A 顶点作为中间顶点是，B->A->C 的距离由 N->9，同理 C 到 B；C->A->G 的距离由 N->12，同理 G 到 C 
        2) 更换中间顶点，循环执行操作，直到所有顶点都作为中间顶点更新后，计算结束
```
![img_2.png](img_2.png)
![img_3.png](img_3.png)
```java
三层循环
最内层是终点
中层是出发节点
最外层是中间节点，即中间节点循环内有两个循环，将以该点为中间节点的情况全部遍历完
```
###最佳应用-最短路径
![img_4.png](img_4.png)
```java
        1) 胜利乡有 7 个村庄(A, B, C, D, E, F, G)
        2) 各个村庄的距离用边线表示(权) ，比如 A – B 距离 5 公里
        3) 问：如何计算出各村庄到 其它各村庄的最短距离? 
        4) 代码实现
```
###代码
```java
#include<stdio.h>
#include<stdlib.h>
#define MaxVertices 100 //假设包含100个顶点
#define MaxWeight 32767 //不邻接时为32767，但输出时用 "∞"
#define MAXV 10
#define INF 32767
typedef struct{ //包含权的邻接矩阵的的定义
    char Vertices[MaxVertices];  //顶点信息的数组
    int Edge[MaxVertices][MaxVertices]; //边的权信息的数组
    int numV; //当前的顶点数
    int numE; //当前的边数
}AdjMatrix;

void CreateGraph(AdjMatrix *G) //图的生成函数
{ 
    int n,e,vi,vj,w,i,j;
    printf("请输入图的顶点数和边数（以空格分隔）：");
    scanf("%d%d",&n,&e);
    G->numV=n;G->numE=e;
    for(i=0;i<n;i++) //图的初始化
        for(j=0;j<n;j++)
            { 
            if(i==j)
                G->Edge[i][j]=0;
            else 
                G->Edge[i][j]=32767;
            }
    for(i=0;i<n;i++)
        for(i=0;i<G->numV;i++) //将顶点存入数组中
        { 
        printf("请输入第%d个顶点的信息(整型):",i+1);  
      // G->adjlist[i].vertex=getchar(); 
        scanf(" %c",&G->Vertices[i]);
        }
    printf("\n");

    for(i=0;i<G->numE;i++)
    { 
        printf("请输入边的信息i,j,w(以空格分隔):");
        scanf("%d%d%d",&vi,&vj,&w); 
        //若为不带权值的图，则w输入1
        //若为带权值的图，则w输入对应权值

        G->Edge[vi-1][vj-1]=w;//①
        G->Edge[vj-1][vi-1]=w;//②
        //无向图具有对称性的规律，通过①②实现
        //有向图不具备此性质，所以只需要①
    }
}
void DispGraph(AdjMatrix G) //输出邻接矩阵的信息
{ 
    int i,j;
    printf("\n输出顶点的信息（整型）:\n");
    for(i=0;i<G.numV;i++)
        printf("%8c",G.Vertices[i]);

    printf("\n输出邻接矩阵:\n");
    printf("\t");
    for(i=0;i<G.numV;i++)
        printf("%8c",G.Vertices[i]);

    for(i=0;i<G.numV;i++)
    { 
        printf("\n%8d",i+1);
        for(j=0;j<G.numV;j++)
        { 
        if(G.Edge[i][j]==32767) 
        //两点之间无连接时权值为默认的32767，但输出时为了方便输出 "∞"
            printf("%8s", "∞");
        else
            printf("%8d",G.Edge[i][j]);
        }
        printf("\n");   
    }
}
void Ppath(int path[][MaxVertices],int i,int j)
{
    int k;
    k=path[i][j];
    if (k==-1)
    {
        return;
    }

    Ppath(path,i,k);
    printf("%d->",k);
    Ppath(path,k,j);
}

void Dispath(int A[][MaxVertices],int path[][MaxVertices],int n)
{
    int i,j;
    for (i=0;i<n;i++)
    {
        for (j=0;j<n;j++)
        {
            if (A[i][j]==INF)
            {
                if (i!=j)
                {
                    printf("从%d到%d没有路径\n",i,j);
                }
            }
            else
            {
                printf("  从%d到%d的最短路径长度为：%d ",i,j,A[i][j]);
                printf("路径：%d->",i);

                Ppath(path,i,j);//两点i,j之间还有其他中继结点，则循环套用次函数
                printf("%d\n",j);
            }
        }
    }
}
void Floyd(AdjMatrix *G)
{
    int A[MaxVertices][MaxVertices],path[MaxVertices][MaxVertices];
    int i,j,k;
    //初始化
    for (i=0;i<G->numV;i++)
    {
        for (j=0;j<G->numV;j++)
        {
            A[i][j]=G->Edge[i][j];
            path[i][j]=-1;
        }
    }
//三重循环，floyd算法核心
    for (k=0;k<G->numV;k++) //中间节点
    {
        for (i=0;i<G->numV;i++)  //出发节点
        { 
            for (j=0;j<G->numV;j++) /终点
            {
                if (A[i][j]>A[i][k]+A[k][j])
                {
                    A[i][j]=A[i][k]+A[k][j]; //覆盖两点间最短距离
                    path[i][j]=k;  //记录中间节点
                }
            }
        }
    }
    Dispath(A,path,G->numV);//输出函数
}


int main()
{ 
    AdjMatrix G;
    freopen("1.txt","r",stdin);
    CreateGraph(&G);
    Floyd(&G);
    DispGraph(G);
}


```
###理解
```java
2.不相邻的顶点i,j邻接矩阵中a[i][j]=INF(最大值)
```