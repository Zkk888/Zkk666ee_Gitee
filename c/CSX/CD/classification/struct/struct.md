```java
/*------------------- 一、包含的头文件---------------------*/

#include <malloc.h> //包含内存分配函数的函数声明;还定义常量和表现由堆例程使用的类型
#include <stdio.h> //标准输入输出头文件
#include <conio.h> //定义了通过控制台进行数据输入和数据输出的函数
#include <stdlib.h> //定义了五种类型、一些宏和通用工具函数.包含了C、C++语言的最常用的系统函数
#include <string> 
#include <time.h> //时间和日期处理函数
#include <windows.h>

using namespace std; //使用命名空间std

/*------------------- 二、函数结果状态代码-------------------*/

#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0

#define EQ(a,b) ((a)==(b))
#define LT(a,b) ((a)<(b))
#define HT(a,b) ((a)>(b)

#define m 3 //2-3树的阶
#define N 20 // 每种书最大库存20本、读者最多每人借 20/4 = 5 本

/*------------------- 三、数据类型定义-------------------*/

typedef int Status; //函数的类型,其值是函数结果状态代码
typedef int KeyType; //设关键字域为整型

/*--------------------- 四、书与读者的结构定义---------------------*/

/*---------------- 4.1 记录类型 ----------------*/
        //包括读者记录、书目记录、图书出借记录、读者借阅记录

typedef struct{
	KeyType index; //书号
	char B_name[1][20];//书名，可以为中文
	char B_writer[1][20];//著者，可以中文
	int stack;//现存量
	int total;//总库存量
	int tag;//标志是否被预约 1 是 0 否
	struct Lend{
		struct rNode *B_reader[N];//借阅者指针
		char* term[N];//归还期限，暂设置为天数
		int l_num;//已经借出书的数量
	}lend;//出借记录类型
}B_Record,*b_Record; //书目记录类型

typedef struct R_Record{
	KeyType card; //卡号
	char R_name[1][20];//姓名
	char tel[11];//手机号码
	char* PassWord;
	struct Borrow{
		int yuyue;//存放预约的书号，最多一本
		struct bNode *R_book[N/4];//借阅书指针
		char* term[N/4];//归还期限
		int b_num;//已经借阅书的数量
	}bor;//借阅记录类型
}R_Record,*r_Record; //读者记录类型

/*---------------- 4.2 内结点类型 ----------------*/
        /*-------对书目和读者的进一步封装--------*/
        //出借书节点和借阅者节点

typedef struct bNode{ 
	KeyType index; //关键字向量
	struct B_Node *child; //子树指针向量
	B_Record rec; //记录指针向量
}bNode,*Bode;//借阅书目结点向量类型

typedef struct rNode{
    KeyType card; //卡号向量
    struct R_Node *child; //子树指针向量--!!注意是子树！
    R_Record rec; //记录指针向量
  }rNode,*Rode; //借阅者结点向量类型

/*---------------- 4.3 树结点类型 ----------------*/
        //把节点编成树

typedef struct B_Node{
	int BookNum; //结点中书目个数，即结点的大小
	int level;  //层次
	struct B_Node *pa; //指向双亲结点
	struct B_Node *lBro, *rBro;  //兄弟
	struct bNode node[m+1];//除child外，其它0号单元未用
}B_Node,*Book; //书树结点和书树的类型

typedef struct R_Node{
	int ReaderNum; //结点中读者个数，即结点的大小
	int level;// 层次
	struct R_Node *pa; //指向双亲结点
	struct R_Node *lBro, *rBro;  //兄弟
	struct rNode node[m+1]; //除child外，0号单元未用
}R_Node,*Reader; //读者树结点和读者树的类型

/*---------------- 4.4 查找结果类型 ----------------*/

typedef struct{
	B_Node *pb; //指向找到的结点
	int i; //1..m，在结点中的关键字序号
	int tag; // 1:查找成功，O:查找失败
}B_Result; //书树的查找结果类型

typedef struct{
	R_Node *pr; //指向找到的结点
	int i; //1..m，在结点中的关键字序号
	int tag; // 1:查找成功，O:查找失败
}R_Result; //读者树的查找结果类型

/*--------------------- 五、定义的全局变量---------------------*/

static Book BK;   //索引
static Book Broot;//用于记录图书树根

static Reader Rr;  //索引
static Reader Rroot;//用于记录读者树根

FILE *fp;//打开的记录文件log.txt
```