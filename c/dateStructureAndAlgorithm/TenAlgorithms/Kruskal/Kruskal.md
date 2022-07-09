##克鲁斯卡尔算法
###克鲁斯卡尔算法介绍
![img.png](img.png)
```java
        1) 克鲁斯卡尔(Kruskal)算法，是用来求加权连通图的最小生成树的算法。 
        2) 基本思想：按照权值从小到大的顺序选择 n-1 条边，并保证这 n-1 条边不构成回路
        3) 具体做法：首先构造一个只含 n 个顶点的森林，然后依权值从小到大从连通网中选择边加入到森林中，并使森 林中不产生回路，直至森林变成一棵树为止
```
###克鲁斯卡尔算法图解
![img_1.png](img_1.png)
![img_2.png](img_2.png)
```java
        第 1 步：将边<E,F>加入 R 中。 边<E,F>的权值最小，因此将它加入到最小生成树结果 R 中。
        第 2 步：将边<C,D>加入 R 中。 上一步操作之后，边<C,D>的权值最小，因此将它加入到最小生成树结果 R 中。 
        第 3 步：将边<D,E>加入 R 中。 上一步操作之后，边<D,E>的权值最小，因此将它加入到最小生成树结果 R 中。 
        第 4 步：将边<B,F>加入 R 中。 上一步操作之后，边<C,E>的权值最小，但<C,E>会和已有的边构成回路；因此，跳过边<C,E>。同理，跳 过边<C,F>。将边<B,F>加入到最小生成树结果 R 中。 
        第 5 步：将边<E,G>加入 R 中。 上一步操作之后，边<E,G>的权值最小，因此将它加入到最小生成树结果 R 中。 
        第 6 步：将边<A,B>加入 R 中。 上一步操作之后，边<F,G>的权值最小，但<F,G>会和已有的边构成回路；因此，跳过边<F,G>。同理，跳 过边<B,C>。将边<A,B>加入到最小生成树结果 R 中。
        此时，最小生成树构造完成！它包括的边依次是：<E,F> <C,D> <D,E> <B,F> <E,G> <A,B>。
```
###克鲁斯卡尔算法分析
```java
根据前面介绍的克鲁斯卡尔算法的基本思想和做法，我们能够了解到，克鲁斯卡尔算法重点需要解决的以下两个问 题：
        问题一 对图的所有边按照权值大小进行排序。 
        问题二 将边添加到最小生成树中时，怎么样判断是否形成了回路。 
            问题一很好解决，采用排序算法进行排序即可。 
                //问题二的解决方式与prim算法防止重复添加边到最小生成树有关
            问题二，处理方式是：记录顶点在"最小生成树"中的终点，顶点的终点是"在最小生成树中与它连通的最大顶点"。 然后每次需要将一条边添加到最小生存树时，判断该边的两个顶点的终点是否重合，重合的话则会构成回路
```
####理解顶点的终点
####如何判断是否构成回路-举例说明(如图)
![img_5.png](img_5.png)
```java
在将<E,F> <C,D> <D,E>加入到最小生成树 R 中之后，这几条边的顶点就都有了终点：
        (01) C 的终点是 F。
        (02) D 的终点是 F。
        (03) E 的终点是 F。
        (04) F 的终点是 F。
        
        按ABCDEF顺序生成的无向图
        索引最大为F
       ！！！将顶点 加入最小生成树后，该顶点才在原无向图中有终点这个概念！！！
        
关于终点的说明： 
        1) 就是将所有顶点按照从小到大的顺序排列好之后；某个顶点的终点就是"与它连通的最大顶点"。
        2) 因此，接下来，虽然<C,E>是权值最小的边。但是 C 和 E 的终点都是 F，即它们的终点相同，
            因此，将<C,E> 加入最小生成树的话，会形成回路。这就是判断回路的方式。
            也就是说，我们加入的边的两个顶点不能都指向同一 个终点，否则将构成回路。【后面有代码说明】
```
###1 应用场景-公交站问题
![img_4.png](img_4.png)
```java
        1) 某城市新增 7 个站点(A, B, C, D, E, F, G) ，现在需要修路把 7 个站点连通 
        2) 各个站点的距离用边线表示(权) ，比如 A – B 距离 12 公里 
        3) 问：如何修路保证各个站点都能连通，并且总的修建公路总里程最短?
```
###最小生成树克鲁斯卡尔算法
####代码
```java
#include <stdio.h>
#include <stdlib.h>
 
#define MAXEDGE 10
#define MAXVEX 6
 
//边集数组表示图
struct Edge{
	int a;
	int b;
	int weight;
};
struct MGraph{
	int numVertexes;
	int numEdges;
	int *vex;
	Edge *edges;
};
 
 
int Find(int *parent,int f)  //并查集算法找到顶点的终点
{
	while(parent[f]!=-1) //注意！！此处是循环while而非判断if
		f=parent[f];
	return f;  //注意！！！！！！！！return的是f不是-1
}
 
int IsCompleted(int *parent)
{
	int i;
	int n=0;
	for(i=0;i<MAXVEX;++i)
	{
		if(parent[i]!=-1)
			++n;
	}
	if(n==MAXVEX-1)  //最小生成树的特点是n各节点有n-1条边
		return 1;
	else
		return 0;
}
 
void MiniSpanTree_Kruskal(MGraph *G)
{
	int i,n,m;
	//Edge edges[MAXEDGE];  //边集数组
	int parent[MAXVEX];  //判断边与边之间是否形成环路,元素值parent[i]非0时表示结点i与parent[i]之间的边已确定为生成树的某一条边
 
	for(i=0;i<G->numVertexes;++i)
		parent[i]=-1;
 
	for(i=0;i<G->numEdges;++i)
	{
		n=Find(parent,G->edges[i].a); 
		m=Find(parent,G->edges[i].b);
 
		
		if(n!=m)   //并查集中的join()
		{
			parent[n]=m;    //核心！！！！
			printf("(%d,%d)  %d\n",G->edges[i].a,G->edges[i].b,G->edges[i].weight);
		}
		//怎么判断生成树已连通原图，即已生成生成树
		if(IsCompleted(parent))
			return;
	}
}
 
void main()  
{  
    MGraph *my_g=(struct MGraph*)malloc(sizeof(struct MGraph));  
    int i,j;  
    int t=0;  
    my_g->numVertexes=6;
	my_g->numEdges=10;
    my_g->vex=(int*)malloc(sizeof(char)*my_g->numVertexes);  
    if(!my_g->vex) return;  
    for(i=0;i<my_g->numVertexes;++i)  //一维数组(图中各结点编号)初始化{0,1,2,3,4,5}  
        my_g->vex[i]=i;  
    my_g->edges=(Edge*)malloc(sizeof(Edge)*MAXEDGE);
	if(!my_g->edges)  return;
	//简单起见，边集数组(按边的权值从小到大排序)直接输入
        //要不就是加个排序
	my_g->edges[0].a=0; my_g->edges[0].b=2; my_g->edges[0].weight=1;
	my_g->edges[1].a=3; my_g->edges[1].b=5; my_g->edges[1].weight=2;
	my_g->edges[2].a=1; my_g->edges[2].b=4; my_g->edges[2].weight=3;
	my_g->edges[3].a=2; my_g->edges[3].b=5; my_g->edges[3].weight=4;
	my_g->edges[4].a=0; my_g->edges[4].b=3; my_g->edges[4].weight=5;
	my_g->edges[5].a=1; my_g->edges[5].b=2; my_g->edges[5].weight=5;
	my_g->edges[6].a=2; my_g->edges[6].b=4; my_g->edges[6].weight=5;
	my_g->edges[7].a=0; my_g->edges[7].b=1; my_g->edges[7].weight=6;
	my_g->edges[8].a=4; my_g->edges[8].b=5; my_g->edges[8].weight=6;
	my_g->edges[9].a=2; my_g->edges[9].b=3; my_g->edges[9].weight=7;
  
    MiniSpanTree_Kruskal(my_g);  
}  
```