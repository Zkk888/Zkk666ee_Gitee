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

/*---------------- 4.1 存放记录类型 ----------------*/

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

typedef struct bNode{ 
	KeyType index; //关键字向量
	struct B_Node *child; //子树指针向量
	B_Record rec; //记录指针向量
}bNode,*Bode;//书目结点向量类型

typedef struct rNode{
    KeyType card; //卡号向量
    struct R_Node *child; //子树指针向量
    R_Record rec; //记录指针向量
  }rNode,*Rode; //读者结点向量类型

/*---------------- 4.3 树结点类型 ----------------*/

typedef struct B_Node{
	int BookNum; //结点中书目个数，即结点的大小
	int level;
	struct B_Node *pa; //指向双亲结点
	struct B_Node *lBro, *rBro;
	struct bNode node[m+1];//除child外，其它0号单元未用
}B_Node,*Book; //书树结点和书树的类型

typedef struct R_Node{
	int ReaderNum; //结点中读者个数，即结点的大小
	int level;
	struct R_Node *pa; //指向双亲结点
	struct R_Node *lBro, *rBro;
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

static Book BK;
static Book Broot;//用于记录图书树根

static Reader Rr;
static Reader Rroot;//用于记录读者树根

FILE *fp;//打开的记录文件log.txt

/*---------------------六、全部菜单函数------------------------*/

void main();//主函数
void menu();//主菜单
void Reader_menu(Reader &T, int i);//读者服务菜单
void Admin_menu();//管理员管理菜单
void R_log_menu();//读者登录/注册界面
void A_log_menu();//管理员登录界面(不允许注册)

/*-----------------------------文件操作函数------------------------------------*/

/*-----------------------------    get_time    ------------------------------*/

char* get_time(int i){//获得本地时间
	char* date = (char*)malloc(sizeof(char)*20);
	time_t nowtime;
	struct tm *timeinfo;
	time(&nowtime);// 获取当前的系统时间
	timeinfo = localtime(&nowtime);	//把所偏移的秒数时间转换为日历时间
	int year = timeinfo->tm_year + 1900; //年份从1900年开始
	int mon = timeinfo->tm_mon + 3; // 月份从0开始算起，借书时间为2个月
	int day = timeinfo->tm_mday; // 月份的天数，从1开始
	int hour = timeinfo->tm_hour;
	int min = timeinfo->tm_min;
	int sec = timeinfo->tm_sec;
	if(i){
		sprintf(date, "%s%d%s%d%s%d%s", "[", hour, ":", min, ":", sec, "]");
		fprintf(fp, date);
	}
	else
		sprintf(date, "%s%d%s%d%s%d%s", "[", year, "-", mon, "-", day, "]");
	return date;
}

/*-----------------------------    save_printf    ------------------------------*/

void save_printf(char* str){//不带时间，打印字符串str
	fprintf(fp,str);
	printf(str);
}

/*-----------------------------    save_printf    ------------------------------*/

Status save_printf(int i, char* str){//带时间，打印字符串str
	get_time(1);
	fprintf(fp,str);//打印到文件fp中
	printf(str);//打印到dos界面上
	return TRUE;
}

/*-----------------------------    save_gets    ------------------------------*/

Status save_gets(char* s){//输入函数
	fprintf(fp,"→  ");
	gets(s);
	fprintf(fp,s);
	fputc('\n',fp);//对文件输出换行，旨在排版
	return TRUE;
}

/*-----------------------------    gotoxy    ------------------------------*/

void gotoxy(int x,int y){//光标定位
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord );
	//设置光标位置为 x，y
}

/*-----------------------------    getxy    ------------------------------*/

void getxy(int &x, int &y){//获得光标当前位置
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);//获得屏幕缓冲区的句柄
	CONSOLE_SCREEN_BUFFER_INFO  bInfo;
	GetConsoleScreenBufferInfo(hOut, &bInfo);//获得光标位置
	x = bInfo.dwCursorPosition.X;
	y = bInfo.dwCursorPosition.Y;
}

/*--------------------------图书树 的 基本操作函数-----------------------------*/

/*-----------------------------    Init_Brec    ------------------------------*/

void Init_Brec(B_Record &rec){//初始化记录
	memset(rec.B_name[0], 0, 20);
	memset(rec.B_writer[0], 0, 20);//填充其指向的内存中每个字节
	rec.index = NULL;
	rec.stack = NULL;
	rec.total = NULL;
	for(int i=0;i<N;i++){
		rec.lend.B_reader[i] = (Rode)malloc(sizeof(rNode));
		rec.lend.B_reader[i]->card = NULL;
		rec.lend.B_reader[i]->rec.card = NULL;
		memset(rec.lend.B_reader[i]->rec.R_name[0],0,20);
		rec.lend.B_reader[i]->rec.tel[0] = NULL;
		rec.lend.term[i] = NULL;
	}
	rec.tag = NULL;//初始标志为 没被预约
	rec.lend.l_num = NULL;
}

/*-----------------------------    Init_Book    ------------------------------*/

void Init_Book(Book &DT){//初始化整个结点
	DT = (Book)malloc(sizeof(B_Node));
	DT->BookNum = NULL;
	DT->pa = NULL;
	DT->lBro = NULL;
	DT->rBro = NULL;
	DT->level = NULL;
	for(int i=0;i<=m;i++){//m为3，3个内结点依次初始化
		DT->node[i].index = NULL;
		DT->node[i].child = NULL;
		Init_Brec(DT->node[i].rec);
	}
}

/*-----------------------------    Search_BK    ------------------------------*/

int Search_BK(Book T, KeyType k){//返回结点位置\插入位置
	int i=0,j;
	for(j=1;j<=T->BookNum;j++){
		if(T->node[j].index<=k){
			i=j;
		}
	}
	return i;
}

/*-----------------------------    Search_Book    ------------------------------*/

B_Result Search_Book(Book T, KeyType k){//查找书在图书树中的位置	
	Book p = T, q; //初始化，p指向待查结点，q指向p的双亲
	Init_Book(q);
	Status found = FALSE;//标志是否找到结点
	int i = 0;
	B_Result r;
	while(p && !found){
		i = Search_BK(p, k); 
		if(i>0 && p->node[i].index==k) //找到待查关键字
			found = TRUE;
		else{
			q = p;
			p = p->node[i].child;//继续在子树查找
		}
	}
	r.i = i;
	if(found){ //查找成功
		r.pb = p;
		r.tag = TRUE;
	}
	else {//查找不成功，返回K的插入位置信息
		r.pb = q;
		r.tag = FALSE;
	}
	return r;
}

/*-----------------------------    Insert_BK    ------------------------------*/

void Insert_BK(Book &q, int i, B_Record r, Book &ap){//插入记录给内结点i+1
	int j;
	for(j=q->BookNum; j>i; j--){//空出q->node[i+1]
		q->node[j+1] = q->node[j];
	}
	q->node[i+1].index = r.index;
	q->node[i+1].child = ap;//修正孩子指针
	if(ap){//若孩子存在
		ap->pa = q;//修正父亲指针
	}
	q->node[i+1].rec = r;
	q->BookNum++;
}

/*-----------------------------    Split_BK    ------------------------------*/

void Split_BK(Book &q, Book &ap){//分裂结点
	int i, s = (m+1)/2;//中间记录上提
	Init_Book(ap);
	ap->node[0].child = q->node[s].child; //后一半移入ap
	if(ap->node[0].child)
		ap->node[0].child->pa = ap;
	for(i=s+1; i<=q->BookNum; i++){
		ap->node[i-s] = q->node[i];
		if(ap->node[i-s].child){
			ap->node[i-s].child->pa = ap;
		}
	}
	for(i=s; i<=q->BookNum; i++){//清空结点后半记录
		q->node[i].index = NULL;
		q->node[i].child = NULL;
		Init_Brec(q->node[i].rec);
	}
	ap->BookNum = q->BookNum - s;
	ap->pa = q->pa;
	q->BookNum = s-1; //q的前一半保留，修改keynum
	ap->level = q->level;

	ap->rBro = q->rBro; //逆序输入时，防止右兄弟指针遗失
	if(q->rBro)
		q->rBro->lBro = ap; //修正兄弟指针
	q->rBro = ap; //凡是分裂开的两个结点，都属于兄弟关系
	ap->lBro = q;
}

/*-----------------------------    NewRoot_BK    ------------------------------*/

void NewRoot_BK(Book &T, B_Record r, Book ap){//生成新书树根
	Book p;
	Init_Book(p);
	p->node[0].child = T;
	T = p;
	for(int j=0; j <= T->BookNum && T->node[j].child == NULL; j++);									
	if(T->node[j].child){	
		T->node[j].child->pa = T;
		T->level = T->node[j].child->level + 1;//新根层次加1
	}
	T->pa = NULL;
	T->BookNum = 1;
	T->node[1].index = r.index;
	T->node[1].rec = r;
	T->node[1].child = ap;
	if(T->node[1].child)
		T->node[1].child->pa = T;
}

/*-----------------------------    Add_Book    ------------------------------*/

Status Add_Book(Book &T, B_Record &r){//插入书结点
	Book ap;
	ap = NULL;
	B_Record rx;
	B_Result rs = Search_Book(T, r.index);//查找是否已经存在该书
	if(!rs.tag){
		Status finished = FALSE;
		Book q = rs.pb;
		int s;
		int i = rs.i;
		rx = r;
		while(q && !finished){
				Insert_BK(q, i, rx, ap);
			if(q->BookNum < m) 
				finished = TRUE;//标志插入完成
			else{
				s = (m+1)/2;
				rx = q->node[s].rec;
				Split_BK(q, ap);//关键字超过，分裂结点
				q = q->pa;
				if(q){
					i = Search_BK(q, rx.index);
				}
			}
		}
		if(!finished)//根结点被分裂
			NewRoot_BK(T, rx, ap);
		return TRUE;
	}
	else{//存在该书，则只增加数量
		if(rs.pb->node[rs.i].rec.total <= (N - r.total)){//总数不能超过20
			rs.pb->node[rs.i].rec.total += r.total;
			rs.pb->node[rs.i].rec.stack += r.stack;
			return TRUE;
		}
		else
			return FALSE;
	}
}

/*-----------------------------    Print_Brec    ------------------------------*/

void Print_Brec(Book pb, int i){//输出书的记录
	int x=0,y=0;
	printf("\n");
	getxy(x,y);//注意：x是横坐标，y为纵坐标
	gotoxy(x+10,y);
	printf("%d",pb->node[i].rec.index);//书号
	gotoxy(x+20,y);
	printf(pb->node[i].rec.B_name[0]);//书名
	gotoxy(x+40,y);
	printf(pb->node[i].rec.B_writer[0]);//著者
    gotoxy(x+60,y);
	printf("%d",pb->node[i].rec.stack);//现存量
	gotoxy(x+70,y);
	printf("%d",pb->node[i].rec.total);//总库存
}

/*-----------------------------    Delete_BK    ------------------------------*/

void Delete_BK(Book &T, int i){//将位于T内第i个结点删除掉
	T->node[i].child = NULL;
	T->node[i].index = NULL;
	Init_Brec(T->node[i].rec);
	if(i)
		T->BookNum--;
}

/*-----------------------------    Change_Book    ------------------------------*/

void Change_Book(Book &T, int i){//交换次序，删除结点
	for(int j=i; j<T->BookNum; j++){
		T->node[j] = T->node[j+1];
	}
	Delete_BK(T,T->BookNum);
}

/*-----------------------------    Merge_Book    ------------------------------*/

void Merge_Book(Book &T,int i){//合并结点
	Book p = NULL;
	Book q = NULL;
	static int flag;//用来标识 前一步与 左兄弟合并0 还是右兄弟合并1	
	int j;
	if(T->rBro && T->rBro->pa == T->pa &&  T->rBro->BookNum >= (m+1)/2){
							//否则，找右兄弟，符合条件，移位，下移，再上移
		if(T->level != 0){//不是叶子结点
			if(flag == 1)//根据上一步的操作，转移记录位置
				T->node[i-1] = T->node[i];
			q = T->rBro->node[0].child;
			T->rBro->node[0].child = T->rBro->node[1].child;
		}
		flag = 1;//标记
		p = T->rBro;
		int j = Search_BK(p->pa, p->node[1].index);//在父结点，查找上移插入位置
		Insert_BK(T, i, p->pa->node[j].rec, q);
		p->pa->node[j].rec = p->node[1].rec;//替换相关记录
		p->pa->node[j].index = p->node[1].index;
		Change_Book(p, 1);//调换次序，删除之
		Change_Book(T, i);
	}
	else if(T->lBro && T->lBro->pa == T->pa && T->lBro->BookNum >= (m+1)/2){
								//否则，找左兄弟，符合条件，移位，大致同上
		if(T->level != 0){
			if(flag == 1){
				q = T->node[i].child;
			}
			else{//与上不同，有两种转移情况
				q = T->node[i-1].child;
			}
			T->node[0].child = T->lBro->node[T->lBro->BookNum].child;
			T->node[0].child->pa = T;
		}
		Change_Book(T, i);
		flag = 0;
		p = T->lBro;
		int j = Search_BK(p->pa, p->node[p->BookNum].index);
		Insert_BK(T,i-1, p->pa->node[j+1].rec,q);
		p->pa->node[j+1].rec = p->node[p->BookNum].rec;
		p->pa->node[j+1].index = p->node[p->BookNum].index;
		Change_Book(p,p->BookNum);
	}
	else if(T->rBro && T->rBro->pa == T->pa){//否则，与右兄弟移位合并
		if(T->level != 0){
			if(flag == 1)
				q = T->node[i].child;
			else
				q = T->node[0].child;
		}
		Change_Book(T, i);//先换位删除
		flag = 1;
		for(j=1; j<=T->BookNum; j++){//依次将记录转移至右兄弟
			i = Search_BK(T->rBro, T->node[j].index);
			Insert_BK(T->rBro, i, T->node[j].rec, T->node[j].child);
		}
		if(T->rBro->node[0].child){
			p = T->rBro->node[0].child;
			q->pa = T->rBro->node[0].child->pa;//修正父指针
			T->rBro->node[0].child = q;			
		}
		for(j=0; j<=T->pa->BookNum && T->pa->node[j].child != T->rBro; j++) ;
		i = Search_BK(T->rBro, T->pa->node[j].index);
		Insert_BK(T->rBro, i, T->pa->node[j].rec, p);
		if(T->lBro){//重新连接左右兄弟
			T->lBro->rBro = T->rBro;
			T->rBro->lBro = T->lBro;
		}
		else
			T->rBro->lBro = NULL;
		T->rBro = NULL;
		T = T->pa;
		if(T && T->BookNum >= (m+1)/2){//符合要求，调换删除
			T->node[j-1].child = T->node[j].child;
			Change_Book(T, j);
		}
		else{//否则，再次合并
			Merge_Book(T, j);
		}
	}
	else if(T->lBro && T->lBro->pa == T->pa){//否则，与左兄弟移位合并
		if(T->level != 0){
			if(flag == 0)
				p = T->node[0].child;
			else{
				T->node[i-1].child = T->node[i].child;
				p = T->node[0].child;
			}
		}
		Change_Book(T, i);//先换位删除
		flag = 0;
		for(j=1; j<=T->BookNum; j++){//依次将记录转移至左兄弟
			i = Search_BK(T->lBro, T->node[j].index);
			Insert_BK(T->lBro, i, T->node[j].rec, T->node[j].child);
		}
		for(j=0; j<=T->pa->BookNum && T->pa->node[j].child != T; j++) ;
		i = Search_BK(T->lBro, T->pa->node[j].rec.index);
		Insert_BK(T->lBro, i, T->pa->node[j].rec, p); 

		if(T->rBro){//重新连接左右兄弟
			T->rBro->lBro = T->lBro;
			T->lBro->rBro = T->rBro;
		}
		else
			T->lBro->rBro = NULL;
		T->lBro = NULL;
		T = T->pa;
		if(T && T->BookNum < (m+1)/2){
			Merge_Book(T, j);
		}
		else{
			Change_Book(T, j);
		}
	}

	else{//没有左右兄弟，此时必为根结点，删除
		if(flag == 1){
			Change_Book(T, i-1);
		}
		else{
			Change_Book(T, i);
		}
		if(T->BookNum == 0 ){//将根指针指向孩子结点
			if(T->node[0].child){
				Broot = T->node[0].child;
				Broot->pa = NULL;
			}
		}
		T = Broot;//修正T
	}
}

/*-----------------------------    Delete_Book    ------------------------------*/

Status Delete_Book(Book &DT, KeyType k){//删除结点
	//删除主要分为终端结点和非终端结点两种情况
	B_Result rs = Search_Book(DT,k);
	Broot = DT;
	Book p = DT;
	int i = rs.i;
	p = rs.pb;
	if(rs.tag){//该书存在
		if(rs.pb->level != 0){//非叶子结点
			while(p->node[i].child){//先查找
				p = p->node[i].child;
				i = Search_BK(p,k);
			}
			i = i+1;
			rs.pb->node[rs.i].index = p->node[i].index;//替换
			rs.pb->node[rs.i].rec = p->node[i].rec;
		}
		if(p->BookNum >= (m+1)/2){//再删除
			Change_Book(p,i);
		}
		else{
			Merge_Book(p,i);//合并
			if(p == Broot)
				DT = p;
		}
		return TRUE;
	}
	else return FALSE;//不存在，返回错误信息
}

/*-----------------------------    Traverse_BK    ------------------------------*/

void Traverse_BK(Book DT, int level){//按凹入法显示
	Book p = DT;
	char* str;
	str = (char*)malloc(sizeof(char*)*20);
	if(p){
		save_printf("\n\t");
		for(int i =0; i<level - p->level;i++) save_printf("\t");
			sprintf(str,"%d",DT->node[1].index);//将整型书号放入字符串中
			save_printf(str);
		for(int j=2; j <= p->BookNum;j++){
			sprintf(str,",%d",DT->node[j].index);
			save_printf(str);
		}
		for(i=0; i<=p->BookNum; i++){
			if(p->node[i].child!=NULL)
				Traverse_BK(p->node[i].child, level);//递归调用
		}
	}
}

/*-----------------------------    Visit_BK    ------------------------------*/

void Visit_BK(Book DT){//访问输出
	for(int j=1; j <= DT->BookNum;j++){
		Print_Brec(DT,j);
	}
	if(DT->rBro){
		DT = DT->rBro;
		Visit_BK(DT);
	}
}

/*-----------------------------    Traverse_Book    ------------------------------*/

void Traverse_Book(Book DT){//按层遍历
	int i;
	Book p;
	Init_Book(p);
	p = DT;
	if(DT){
		save_printf(1,"\n\t**书号**\t**书名**\t**著者**\t*现存量*   *总库存量*\n");
		for(i=1; i <= DT->level+1; i++){
			Visit_BK(p);
			for(int j=0; j <=p->BookNum && p->node[j].child == NULL; j++) ;
			p = p->node[j].child;
		}
		fprintf(fp,"\n\t此处数据较大，不写入文档，输出为书的各类数据!\n");
	}
    
}

/*-------------------------- 读者树 的 基本操作函数----------------------------*/
//大部分与 图书树 相同，不做过多重复注释
/*-----------------------------    Init_Rrec    ------------------------------*/

void Init_Rrec(R_Record &rec){//初始化记录
	memset(rec.R_name[0], 0, 20);
	rec.card = NULL;
	rec.tel[0] = ' ';
	rec.PassWord = NULL;
	for(int i=0; i<N/4; i++){
		rec.bor.R_book[i] = (Bode)malloc(sizeof(bNode));
		rec.bor.R_book[i]->index = NULL;
		rec.bor.R_book[i]->rec.index = NULL;
		memset(rec.bor.R_book[i]->rec.B_name[0], 0, 20);
		rec.bor.term[i] = NULL;
	}
	rec.bor.yuyue = NULL;//标志预约
	rec.bor.b_num = NULL;
}

/*-----------------------------    Init_Reader    ------------------------------*/

void Init_Reader(Reader &DT){
 //构造一个空的DT
	DT = (Reader)malloc(sizeof(R_Node));
	DT->ReaderNum = NULL;
	DT->pa = NULL;
	DT->lBro = NULL;
	DT->rBro = NULL;
	DT->level = NULL;
	for(int i=0;i<=m;i++){
		DT->node[i].card = NULL;
		DT->node[i].child = NULL;
		Init_Rrec(DT->node[i].rec);
	}
}

/*-----------------------------    Search_Rr    ------------------------------*/

int Search_Rr(Reader T, KeyType k){//查找记录
	int i=0,j;
	for(j=1;j<=T->ReaderNum;j++){
		if(T->node[j].card<=k){
			i=j;
		}
	}
	return i;
}

/*-----------------------------    Search_Reader    ------------------------------*/

R_Result Search_Reader(Reader T, KeyType k){//查找读者	
	Reader p=T, q; //初始化，p指向待查结点，q指向p的双亲
	Init_Reader(q);
	Status found=FALSE;
	int i=0;
	R_Result r;
	while(p && !found){
		i=Search_Rr(p,k); 
		if(i>0 && p->node[i].card==k) //找到待查关键字
			found=TRUE;
		else{
		q=p;
		p=p->node[i].child;
		}
	}
	r.i=i;
	if(found){ //查找成功
		r.pr=p;
		r.tag=1;
	}
	else {//查找不成功，返回K的插入位置信息
		r.pr=q;
		r.tag=0;
	}
	return r;
}

/*-----------------------------    Insert_Rr    ------------------------------*/

void Insert_Rr(Reader &q, int i, R_Record r, Reader ap){//插入读者结点
	int j;
	for(j = q->ReaderNum; j>i; j--) // 空出q->node[i+1]
		q->node[j+1] = q->node[j];
	q->node[i+1].card = r.card;
	q->node[i+1].child = ap;
	if(ap)
		ap->pa = q;
	q->node[i+1].rec = r;
	q->ReaderNum++;
}

/*-----------------------------    Split_Rr    ------------------------------*/

void Split_Rr(Reader &q, Reader &ap){//分裂结点
	int i,s = (m+1)/2;
	Init_Reader(ap);
	ap->node[0].child = q->node[s].child; //后一半移入ap
	if(ap->node[0].child)
		ap->node[0].child->pa = ap;
	for(i=s+1; i<=q->ReaderNum; i++){
		ap->node[i-s] = q->node[i];
		if(ap->node[i-s].child){
			ap->node[i-s].child->pa = ap;
		}
	}
	for(i=s; i<=q->ReaderNum; i++){
		q->node[i].card = NULL;
		q->node[i].child = NULL;
		Init_Rrec(q->node[i].rec);
	}
	ap->ReaderNum = q->ReaderNum - s;
	ap->pa = q->pa;
	q->ReaderNum = s-1; //q的前一半保留，修改keynum
	ap->level = q->level;
	ap->rBro = q->rBro;//逆序输入时，防止右兄弟指针遗失
	if(q->rBro)
		q->rBro->lBro = ap;

	q->rBro = ap;//凡是分裂开的两个结点，都属于兄弟关系
	ap->lBro = q;
}

/*-----------------------------    NewRoot_Rr    ------------------------------*/

void NewRoot_Rr(Reader &T, R_Record r, Reader ap){//建新读者树根
	Reader p;
	Init_Reader(p);
	p->node[0].child = T;
	T = p;
	for(int j=0; j <= T->ReaderNum && T->node[j].child == NULL; j++);
	if(T->node[j].child){	
		T->node[j].child->pa = T;
		T->level = T->node[j].child->level + 1;
	}
	T->pa = NULL;
	T->ReaderNum = 1;
	T->node[1].card = r.card;
	T->node[1].rec = r;
	T->node[1].child = ap;
	if(T->node[1].child)
		T->node[1].child->pa = T;
}

/*-----------------------------    Add_Reader    ------------------------------*/

Status Add_Reader(Reader &T, R_Record &r){//添加读者
	Reader ap;
	ap = NULL;
	R_Record rx;
	R_Result rs = Search_Reader(T, r.card);
	if(!rs.tag){
		Status finished = FALSE;
		Reader q = rs.pr;
		int s;
		int i = rs.i;
		rx = r;
		while(q && !finished){
				Insert_Rr(q, i, rx, ap);
			if(q->ReaderNum < m) 
				finished = TRUE;
			else{
				s = (m+1)/2;
				rx = q->node[s].rec;
				Split_Rr(q, ap);
				q = q->pa;
				if(q){
					i = Search_Rr(q, rx.card);
				}
			}
		}
		if(!finished)
			NewRoot_Rr(T, rx, ap);
		return TRUE;
	}
	else return FALSE;
		
}

/*-----------------------------    Print_Rrec    ------------------------------*/

void Print_Rrec(Reader pr, int i){
	int x, y;
	printf("\n");
	getxy(x, y);
	gotoxy(x+10,y);
	printf("%d", pr->node[i].rec.card);
	gotoxy(x+25, y);
	printf(pr->node[i].rec.R_name[0]);
	gotoxy(x+35, y);
	printf(pr->node[i].rec.tel);
	gotoxy(x+55, y);
	for(int j=0; j<pr->node[i].rec.bor.b_num; j++){
		printf("  %d", pr->node[i].rec.bor.R_book[j]->index);
	}
}

/*-----------------------------    Delete_Rr    ------------------------------*/

void Delete_Rr(Reader &T, int i){//将位于T内第i个结点删除掉
	T->node[i].child = NULL;
	T->node[i].card = NULL;
	Init_Rrec(T->node[i].rec);
	if(i)
		T->ReaderNum--;
}

/*-----------------------------    Change_Reader    ------------------------------*/

void Change_Reader(Reader &T, int i){//交换次序，删除结点
	for(int j=i; j<T->ReaderNum; j++){
		T->node[j] = T->node[j+1];
	}
	Delete_Rr(T,T->ReaderNum);
}

/*-----------------------------    Merge_Reader    ------------------------------*/

void Merge_Reader(Reader &T,int i){//合并结点
	Reader p = NULL;
	Reader q = NULL;
	static int flag;//用来标识 前一步与 左兄弟合并0 还是右兄弟合并1	
	int j;
	if(T->rBro && T->rBro->pa == T->pa &&  T->rBro->ReaderNum >= (m+1)/2){//否则，找右兄弟，符合条件，移位
		if(T->level != 0){
			if(flag == 1)
				T->node[i-1] = T->node[i];
			q = T->rBro->node[0].child;
			T->rBro->node[0].child = T->rBro->node[1].child;
		}
		flag = 1;
		p = T->rBro;
		int j = Search_Rr(p->pa, p->node[1].card);
		Insert_Rr(T,i, p->pa->node[j].rec,q);
		p->pa->node[j].rec = p->node[1].rec;
		p->pa->node[j].card = p->node[1].card;
		Change_Reader(p, 1);
		Change_Reader(T, i);
		
	}
	else if(T->lBro && T->lBro->pa == T->pa && T->lBro->ReaderNum >= (m+1)/2){
							//否则，找左兄弟，符合条件，移位
		if(T->level != 0){
			if(flag == 1){
				q = T->node[i].child;
			}
			else{
				q = T->node[i-1].child;
			}
			T->node[0].child = T->lBro->node[T->lBro->ReaderNum].child;
			T->node[0].child->pa = T;
		}
		Change_Reader(T, i);
		flag = 0;
		p = T->lBro;
		int j = Search_Rr(p->pa, p->node[p->ReaderNum].card);
		Insert_Rr(T, i-1, p->pa->node[j+1].rec, q);
		p->pa->node[j+1].rec = p->node[p->ReaderNum].rec;
		p->pa->node[j+1].card = p->node[p->ReaderNum].card;
		Change_Reader(p, p->ReaderNum);	
	}
	else if(T->rBro && T->rBro->pa == T->pa){//否则，与右兄弟移位合并
		if(T->level != 0){
			if(flag==1)
				q = T->node[i].child;
			else
				q = T->node[0].child;
		}
		Change_Reader(T, i);
		flag = 1;
		for(j=1; j<=T->ReaderNum; j++){
			i = Search_Rr(T->rBro, T->node[j].card);
			Insert_Rr(T->rBro, i, T->node[j].rec, T->node[j].child);
		}
		if(T->rBro->node[0].child){
			p = T->rBro->node[0].child;
			q->pa = T->rBro->node[0].child->pa;//修正父指针
			T->rBro->node[0].child = q;	
		}
		for(j=0; j<=T->pa->ReaderNum && T->pa->node[j].child != T->rBro; j++) ;
		i = Search_Rr(T->rBro, T->pa->node[j].card);
		Insert_Rr(T->rBro, i, T->pa->node[j].rec, p);
		if(T->lBro){
			T->lBro->rBro = T->rBro;
			T->rBro->lBro = T->lBro;
		}
		else{
			T->rBro->lBro = NULL;
		}
		T->rBro = NULL;
		T = T->pa;
		if(T && T->ReaderNum >= (m+1)/2){
			T->node[j-1].child = T->node[j].child;
			Change_Reader(T, j);
		}
		else{
			Merge_Reader(T,j);
		}
	}
	else if(T->lBro && T->lBro->pa == T->pa){//否则，与左兄弟移位合并
		if(T->level != 0){
			if(flag == 0)
				p = T->node[0].child;
			else{
				T->node[i-1].child = T->node[i].child;
				p = T->node[0].child;
			}
		}
		Change_Reader(T,i);
		flag = 0;
		for(j=1; j<=T->ReaderNum; j++){
			i = Search_Rr(T->lBro, T->node[j].card);
			Insert_Rr(T->lBro,i,T->node[j].rec,T->node[j].child);
		}
		for(j=0; j<=T->pa->ReaderNum && T->pa->node[j].child != T; j++) ;
		i = Search_Rr(T->lBro,T->pa->node[j].rec.card);
		Insert_Rr(T->lBro, i, T->pa->node[j].rec, p); 
		if(T->rBro){
			T->rBro->lBro = T->lBro;
			T->lBro->rBro = T->rBro;
		}
		else{
			T->lBro->rBro = NULL;
		}
		T->lBro = NULL;
		T = T->pa;
		if(T && T->ReaderNum < (m+1)/2){
			Merge_Reader(T, j);
		}
		else{
			Change_Reader(T, j);
		}
	}
	else{
		if(flag == 1){
			Change_Reader(T, i-1);
		}
		else{
			Change_Reader(T, i);
		}
		if(T->ReaderNum == 0){
			if(T->node[0].child){
				Rroot = T->node[0].child;
				Rroot->pa = NULL;
			}
		}
		T = Rroot;
	}
}

/*-----------------------------    Delete_Reader    ------------------------------*/

Status Delete_Reader(Reader &DT, KeyType k){//删除读者
	//删除主要分为终端结点和非终端结点两种情况
	R_Result rs = Search_Reader(DT,k);
	Rroot = DT;
	Reader p = DT;
	int i = rs.i;
	p = rs.pr;
	if(rs.tag){
		if(rs.pr->level != 0){
			while(p->node[i].child){
				p = p->node[i].child;
				i = Search_Rr(p, k);
			}
			i = i+1;
			rs.pr->node[rs.i].card = p->node[i].card;
			rs.pr->node[rs.i].rec = p->node[i].rec;
		}
		if(p->ReaderNum >= (m+1)/2){
			Change_Reader(p, i);
		}
		else{
			Merge_Reader(p, i);
			if(p == Rroot)
				DT = p;
		}
		return TRUE;
	}
	else return FALSE;
}

/*-----------------------------    Traverse_Rr    ------------------------------*/

void Traverse_Rr(Reader DT, int level){//按凹入法显示
	Reader p = DT;
	char* str = (char*)malloc(sizeof(char*)*20);
	if(p){
		save_printf("\n\t");
		for(int i =0; i<level - p->level;i++) save_printf("\t");
			sprintf(str,"%d",DT->node[1].card);
			save_printf(str);
		for(int j=2; j <= p->ReaderNum;j++){
			sprintf(str,"%d",DT->node[j].card);
			save_printf(str);
		}
		for(i=0; i<=p->ReaderNum; i++){
			if(p->node[i].child!=NULL)
				Traverse_Rr(p->node[i].child, level);
		}
	}
}

/*-----------------------------    Visit_Rr    ------------------------------*/

void Visit_Rr(Reader DT){
		for(int j=1; j <= DT->ReaderNum;j++){
			Print_Rrec(DT,j);
		}
		if(DT->rBro){
			DT = DT->rBro;
			Visit_Rr(DT);
		}
}

/*-----------------------------    Traverse_Reader    ------------------------------*/

void Traverse_Reader(Reader DT){//按层遍历
	int i;
	Reader p;
	Init_Reader(p);
	p = DT;
	if(DT){
		save_printf(1,"\n\t**卡号**\t**姓名**\t**手机**\t**所借图书书号**\n");
		fprintf(fp,"\n此处数据量可能较大，不写入文档，输出为各读者的详细信息!");
		for(i=1; i <= DT->level+1; i++){
			Visit_Rr(p);
			for(int j=0; j <=p->ReaderNum && p->node[j].child == NULL; j++) ;
			p = p->node[j].child;
		}	
	}
}

/*----------------------------------读者的功能函数----------------------------------*/

/*-----------------------------    R_Search_Book    ------------------------------*/

void R_Search_Book(Reader &T, int i){//查找图书，预约图书
	char s[2];
	int index;
	save_printf(1, "\n\t请输入您要查看的书的书号!\n\t书号:  ");
	do{
		save_gets(s);
		index = atoi(s);//转换为整型，非法输入转为0
		if(index <= 0 || index > 9999999) save_printf(1, "\n\t输入有误，请重新输入(1→9999999)!\n\t书号:  ");
	}while(index <= 0 || index > 9999999);
	B_Result re = Search_Book(BK, index);
	if(!re.tag)
		save_printf(1, "\n\t查找失败，馆内不存在该书!\n");
	else{
		printf("\n\t**书号**\t**书名**\t**著者**\t*现存量*   *总库存量*\n");
		Print_Brec(re.pb ,re.i);
		fprintf(fp,"\n");
		printf("\n");
		save_printf(1,"\n\t是否预约本书？ 1: 是   0: 否  ");
		save_gets(s);
		int j = atoi(s);
		if(j == 1){
			if(re.pb->node[re.i].rec.tag != NULL){
				save_printf(1, "\n\t本书已经被预约!\n");
			}

			else if(re.pb->node[re.i].rec.stack != NULL){
				save_printf(1, "\n\t该书尚有库存，请尽快借阅!!");
			}
			else{
				if(T->node[i].rec.bor.yuyue == NULL){				
					T->node[i].rec.bor.yuyue = index;
					re.pb->node[re.i].rec.tag = 1;
					save_printf(1, "\n\t预约成功，若本书回馆，会在您下次登录时通知您，谢谢!!\n");
				}
				else
					save_printf(1, "\n\t您的预约队列已满，请等待!!\n");
			}
		}
	}
}

/*-----------------------------    R_Borrow_Book    ------------------------------*/

void R_Borrow_Book(Reader &T, int i){//借阅图书
	char s[2];
	int index;
	if(T->node[i].rec.bor.b_num == N/4){
		save_printf(1,"\n\t您已经借阅了 5 本书,已达到上限,请至少归还 1 本后再继续借书!\n");
	}
	else{
		save_printf(1,"\n\t请输入您要借阅的书的书号:  ");
		do{
			save_gets(s);
			index = atoi(s);
			if(index <= 0 || index > 9999999) save_printf(1,"\n\t输入有误，请重新输入(1→9999999)!\n\t书号:  ");
		}while(index <= 0 || index > 9999999);
		B_Result re = Search_Book(BK, index);
		if(!re.tag)
			save_printf(1,"\n\t借阅失败，馆内不存在该书!\n");
		else{
			if(re.pb->node[re.i].rec.stack == 0){
				save_printf(1,"\n\t借阅失败，该书现存量为 0 !\n");
			}
			else{
				if(re.pb->node[re.i].rec.tag == 1){
					save_printf(1,"\n\t该书已经被预约!\n");
				}
				else{
					int l_num = re.pb->node[re.i].rec.lend.l_num;
					int b_num = T->node[i].rec.bor.b_num;
					re.pb->node[re.i].rec.stack--;
					T->node[i].rec.bor.term[b_num] = get_time(0);//设置借阅期限
					re.pb->node[re.i].rec.lend.term[l_num] = get_time(0);
					T->node[i].rec.bor.b_num++;//借书数+1
					re.pb->node[re.i].rec.lend.l_num++;//借出数+1
					*re.pb->node[re.i].rec.lend.B_reader[l_num] = T->node[i];//复制指针内容
					*T->node[i].rec.bor.R_book[b_num] = re.pb->node[re.i];
					save_printf(1,"\n\t借阅成功!\n");
				}
			}
		}
	}
}

/*-----------------------------    R_Return_Book    ------------------------------*/

void R_Return_Book(Reader &T, int i){//归还图书
	char s[2]; //接收输入选择的容器
	int index;//书号
	int j, k;
	save_printf(1,"\n\t请输入您要归还的书的书号:  ");
	do{
		save_gets(s);
		index = atoi(s); //自动转换，非法输入转为0
		if(index <= 0 || index > 9999999) save_printf(1,"\n\t输入有误，请重新输入(1→9999999)!\n\t书号:  ");
	}while(index <= 0 || index > 9999999);

	for(j=0; j<T->node[i].rec.bor.b_num && index != T->node[i].rec.bor.R_book[j]->index; j++) ;//查找对应书号

	if(j==T->node[i].rec.bor.b_num){//最后一本也不是输入的书号的书
		save_printf(1,"\n\t你没有借阅该书,请返回确认后,重新选择!\n");
	}
	else{
		B_Result re = Search_Book(BK, index);
		if(re.tag){//库存里存在此书，则修改相关参数
			for(k=0;re.pb->node[re.i].rec.lend.B_reader[k]->card != T->node[i].card; k++);//查找对应卡号
			for( ;k<re.pb->node[re.i].rec.lend.l_num-1;k++){
				re.pb->node[re.i].rec.lend.B_reader[k] = re.pb->node[re.i].rec.lend.B_reader[k+1];
				re.pb->node[re.i].rec.lend.term[k] = re.pb->node[re.i].rec.lend.term[k+1];
			}
			//将记录置空，并减少书结点的借出书数
			re.pb->node[re.i].rec.lend.B_reader[k]->card = NULL;
			re.pb->node[re.i].rec.lend.B_reader[k]->rec.card = NULL;
			memset(re.pb->node[re.i].rec.lend.B_reader[k]->rec.R_name[0], 0, 20);
			re.pb->node[re.i].rec.lend.B_reader[k]->rec.tel[0] = NULL;
			re.pb->node[re.i].rec.lend.term[k] = NULL;
			re.pb->node[re.i].rec.stack++;
			re.pb->node[re.i].rec.lend.l_num--;
		}
		else{//此情况只在该书已经被管理员删除时出现
			T->node[i].rec.bor.R_book[j]->rec.stack = T->node[i].rec.bor.R_book[j]->rec.total = 1;
			Add_Book(BK, T->node[i].rec.bor.R_book[j]->rec);
		}
		for(  ; j<T->node[i].rec.bor.b_num-1; j++){//书结点下标从0开始，而借书数从1开始
			*T->node[i].rec.bor.R_book[j] = *T->node[i].rec.bor.R_book[j+1];//R_Book是指针
			T->node[i].rec.bor.term[j] = T->node[i].rec.bor.term[j+1];
		}
		T->node[i].rec.bor.R_book[j]->index = NULL;
		T->node[i].rec.bor.R_book[j]->rec.index = NULL;
		memset(T->node[i].rec.bor.R_book[j]->rec.B_name[0], 0, 20);
		T->node[i].rec.bor.term[j] = NULL;
		T->node[i].rec.bor.b_num--;
		save_printf(1,"\n\t归还成功!\n");
	}
}

/*-----------------------------    R_Search_borB    ------------------------------*/

void R_Search_borB(Reader T, int i){//查看借阅图书
	int x,y;
	char* str = (char*)malloc(sizeof(char*)*20);
	int j;
	sprintf(str,"\n\n\t\t您已经借阅了 %d 本书:  ",T->node[i].rec.bor.b_num);
	save_printf(1,str);
	printf("\n\t**书号**\t**书名**\t**著者**\t**归还期限**\n");
	for(j=0;j<T->node[i].rec.bor.b_num;j++){
		getxy(x,y);
		gotoxy(x+10,y);
		printf("%d",T->node[i].rec.bor.R_book[j]->rec.index);
		gotoxy(x+23,y);
		printf(T->node[i].rec.bor.R_book[j]->rec.B_name[0]);
		gotoxy(x+40,y);
		printf(T->node[i].rec.bor.R_book[j]->rec.B_writer[0]);
		gotoxy(x+60,y);
		printf("%s\n",T->node[i].rec.bor.term[j]);
	}
	save_printf("\n");
}

/*--------------------------管理员的功能函数-----------------------------*/

/*-----------------------------    A_Read_Book    ------------------------------*/

void A_Read_Book(){//自动从AddBook.txt文件中读取并添加18本书
	B_Record r;
	Init_Brec(r);
	FILE *fpp;
	char content[3][20];
	char* str = (char*)malloc(sizeof(char*)*100);
	for (int i = 0; i<3; i++){
		memset(content[i], 0, 20);
	}
	if((fpp=fopen("AddBook.txt","r"))==NULL){//打开已经记录了18类树的文本
		printf("\n\t\t打开文件出错!系统将在3秒后自动退出!!\n");
		_sleep(1000);save_printf("\t\t\t★");
		_sleep(1000);save_printf("\t★");
		_sleep(1000);save_printf("\t★");
		exit(0);
	}
	for(i=0; i < 18; i++){//依次添加，没增加一类书，显示书库状态一次
		fgets(content[0],20, fpp);
		fgets(r.B_name[0],20,fpp);
		fgets(r.B_writer[0],20,fpp);
		fgets(content[1],20,fpp);
		fgets(content[2],20,fpp);
		r.index = atoi(content[0]);
		r.stack = r.total = atoi(content[1]);
		Add_Book(BK,r);
		sprintf(str,"\n\n\t入库：%d  --------------  书库状态  -----------------\n",r.index);
		save_printf(str);
		Traverse_BK(BK,BK->level);
	}
	fclose(fpp);//关闭文件
}

/*-----------------------------    A_Add_Book    ------------------------------*/

void A_Add_Book(){//添加图书
	char s[2];
	int i;
	int j;
	B_Record r;
	Init_Brec(r);
	do{
		save_printf(1,"\n\t书号:  ");
		save_gets(s);
		r.index = atoi(s);
		if(r.index <= NULL || r.index >9999999) 
			save_printf(1,"\n\t输入有误，请重新输入(1→9999999)!\n");
	}while(r.index<=NULL || r.index > 9999999);
	save_printf(1,"\n\t书名:  ");
	do{
		save_gets(r.B_name[0]);
		j = strlen(r.B_name[0]);
		if(j <= 0 || j > 20)
			save_printf(1,"\n\t您输入的书名有误，请重新输入(1→20字符)：  ");
	}while(j <= 0 || j > 20);
	save_printf(1,"\n\t著者:  ");
	do{
		save_gets(r.B_writer[0]);
		j = strlen(r.B_writer[0]);
		if(j <= 0 || j > 20)
			save_printf(1,"\n\t您输入的著者有误，请重新输入(1→20字符)：  ");
	}while(j <= 0 || j > 20);
	save_printf(1,"\n\t存入数量:  ");
	do{
		save_gets(s);
		r.stack = r.total = atoi(s);
		if(r.total <= NULL || r.total > N ) save_printf(1,"\n\t输入有误，请重新输入(1→20)!:  ");
	}while(r.total <= NULL || r.total > N);
	i = Add_Book(BK,r);
	if(i) save_printf(1,"\n\t添加成功!\n");
	else save_printf(1,"\n\t添加失败!该书书库容量不足!\n");
}

/*-----------------------------    A_Search_Book    ------------------------------*/

void A_Search_Book(){//查找图书
	char s[2];
	char* str=(char*)malloc(sizeof(char*)*20);
	int x, y;
	int i;
	save_printf(1,"\n\t请输入您要查看的书的书号!\n\t\t书号:  ");
	do{
		save_gets(s);
		i = atoi(s);
		if(i <= 0 || i > 9999999) save_printf(1, "\n\t输入有误，请重新输入!(1→9999999)\n\t\t书号:  ");
	}while(i <= NULL || i > 9999999);
	B_Result re;
	re = Search_Book(BK, i);
	if(!re.tag)
		save_printf(1, "\n\t查找失败，馆内不存在该书!\n");
	else{
		printf("\n\t**书号**\t**书名**\t**著者**\t*现存量*   *总库存量*\n");
		Print_Brec(re.pb,re.i);
		save_printf("\n");
		save_printf(1, "\n\t是否显示借阅该书的读者信息? *1. 是   *2. 否  ");
		save_gets(s);
		i = atoi(s);
		if(i == 1){
			if(re.pb->node[re.i].rec.lend.l_num == NULL){
				save_printf(1,"\n\t目前没有读者借阅本书!请返回确认后重新选择!\n");
			}
			else{
				save_printf(1,"\n\t**卡号**\t**姓名**\t**手机**\t**归还期限**\n");
				for(i=0; i<re.pb->node[re.i].rec.lend.l_num; i++){
					save_printf("\n");
					getxy(x,y);
					gotoxy(x+10,y);
					fprintf(fp,"\t");
					sprintf(str,"%d",re.pb->node[re.i].rec.lend.B_reader[i]->rec.card);
					save_printf(str);
					gotoxy(x+23,y);
					fprintf(fp,"\t\t");
					save_printf(re.pb->node[re.i].rec.lend.B_reader[i]->rec.R_name[0]);
					gotoxy(x+40,y);
					fprintf(fp,"\t\t");
					save_printf(re.pb->node[re.i].rec.lend.B_reader[i]->rec.tel);
					gotoxy(x+60,y);
					fprintf(fp,"\t\t");
					sprintf(str,"%s",re.pb->node[re.i].rec.lend.term[i]);
					save_printf(str);
				}
			}
		}
	}
	fprintf(fp,"\n");
	printf("\n");
}

/*-----------------------------    A_Delete_Book    ------------------------------*/

void A_Delete_Book(){//删除图书
	char s[2];
	int i;
	int index;
	save_printf(1,"\n\t请输入您要删除的书的书号:  ");
	do{
		save_gets(s);
		index = atoi(s);
		if(index <= 0 || index > 9999999) save_printf(1,"\n\t输入有误，请重新输入(1→9999999)!\n书号:  ");
	}while(index <= 0 || index > 9999999);
	i = Delete_Book(BK,index);
	if(i) save_printf(1,"\n\t删除成功!\n");
	else save_printf(1,"\n\t删除失败，馆内不存在该书!\n");
}

/*-----------------------------    A_Delete_Reader    ------------------------------*/

void A_Delete_Reader(){//删除读者
	char s[2];
	int i;
	int card;
	save_printf(1,"\n\t请输入您要删除的读者的卡号:  ");
	do{
		save_gets(s);
		card = atoi(s);
		if(card <=0 || card > 9999999) save_printf(1,"\n\t输入有误，请重新输入(1→9999999)!\n卡号:  ");
	}while(card <=0 || card > 9999999);
	i = Delete_Reader(Rr, card);
	if(i) save_printf(1,"\n\t删除成功!\n");
	else save_printf(1,"\n\t删除失败，馆内无该读者信息!\n");
}

/*-----------------------------    Search_All_Book    ------------------------------*/

void Search_All_Book(){//查看所有图书
	char s[2];
	int i;
	system("cls");
	if(!BK || BK->BookNum == 0){
		fprintf(fp,"\n\n\n");
		printf("\n\n\n\n\n");
		save_printf(1,"\n\t\t目前馆内没有图书，请返回并重新选择!\n\n\n\t");
	}
	else{
		save_printf(1,"\n\t请选择显示类型: \n\t*1、凹入显示书号 \n\t*2、显示所有信息\n\t\t选择:  ");
		do{
			save_gets(s);
			i = atoi(s);
			if(i==0) save_printf(1,"\n\t输入有误，请重新选择:  ");
		}while(i==NULL);
		if(i==1){
			get_time(1);
			Traverse_BK(BK,BK->level);
		}
		else if(i==2)
			Traverse_Book(BK);

		save_printf("\n\n\t\t显示完毕...\n");
	}
}

/*-----------------------------    Search_All_Reader    ------------------------------*/

void Search_All_Reader(){//查看所有读者
	char s[2];
	int i;
	system("cls");
	if(!Rr || Rr->ReaderNum == 0)
		save_printf(1,"\n\n\n\n\n\t\t目前馆内没有注册读者，请返回并重新选择!\n\n\n");
	else{
		save_printf(1,"\n\t请选择显示类型: \n\t*1、凹入显示卡号 \n\t*2、显示所有信息\n\t\t选择:  ");
		do{
			save_gets(s);
			i = atoi(s);
			if(i==0) save_printf(1,"\n\t输入有误，请重新选择:  ");
		}while(i==NULL);
		if(i==1)
			Traverse_Rr(Rr,Rr->level);
		else
			Traverse_Reader(Rr);

		save_printf("\n\t\t显示完毕...\n");
	}
}

/*------------------------菜单及测试函数-----------------------------*/

/*-----------------------------    Reader_menu    ------------------------------*/

void Reader_menu(Reader &T, int i){//读者服务菜单
	system("cls");
	system("color f9");
	if(T->node[i].rec.bor.yuyue){
		char* str = (char*)malloc(sizeof(char*)*100);
		B_Result rb = Search_Book(BK,T->node[i].rec.bor.yuyue);
		if(rb.pb->node[rb.i].rec.stack != 0){
			sprintf(str,"\n\n\t您预约的图书  %d  已经回馆,\n\t请在退出前借阅，否则将视为放弃预约!\n",T->node[i].rec.bor.yuyue);
			save_printf(1,str);
			rb.pb->node[rb.i].rec.tag = NULL;
			T->node[i].rec.bor.yuyue = NULL;
		}
	}
	get_time(1);
	save_printf("\n\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※****************读**者**服**务**界**面**************※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※       1: 查找已有图书        2: 借阅现有图书       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※       3: 归还借阅图书        4: 查看借阅图书       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※       5: 查看所有图书        0: 返回登录界面       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	save_printf(1,"\n\t请输入您的选择:  ");
	char s[2];
	int index;
	choice:save_gets(s);
	index = atoi(s);
	if(index==0 && (strcmp(s,"0")!=0)) index=6;
	switch(index){
		case 1:   //查找图书
			R_Search_Book(T,i);
			break;	
		case 2:   //借阅图书
			R_Borrow_Book(T,i);
			break;
		case 3:   //归还图书
			R_Return_Book(T,i);
			break;	
		case 4:   //查找借阅了的图书
			R_Search_borB(T,i);
			break;
		case 5:   //查看全部图书
			Search_All_Book();
			break;
		case 0:  //返回读者登录界面
			fprintf(fp,"\n\t\t\t☆\tReader_menu-->R_log_menu \t☆\n\n");
			R_log_menu();
			break;
		default:
			save_printf(1,"\n\t您的操作有误，请重新选择(0→6):  ");
			goto choice;
			break;
	}
	system("pause");
	fprintf(fp,"\n\t\t\t☆\tReader_menu-->Reader_menu \t☆\n\n");
	Reader_menu(T, i);
	
}

/*-----------------------------    Admin_menu    ------------------------------*/

void Admin_menu(){//系统管理员菜单
	system("cls");
	system("color f9");
	get_time(1);
	save_printf("\n\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※****************系**统**管**理**界**面**************※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※      1: 自动采编入库         2: 手动采编入库       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※      3: 查找馆内图书         4: 删除馆内图书       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※      5: 查看所有图书         6: 删除读者信息       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※      7: 查看所有读者         0: 返回系统界面       ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	save_printf(1,"\n\t请输入您的选择:  ");
	char s[2];
	int i;
	choice:save_gets(s);
	i = atoi(s);
	if(i==0 && (strcmp(s,"0")!=0)) i=8;
	switch(i){
		case 1:   //自动从AddBook.txt文件中读取并添加18本书
			A_Read_Book();
			save_printf("\n\n\t\t已成功从AddBook.txt中读入18类书!!");
			break;
		case 2:   //添加图书
			A_Add_Book();
			save_printf(1,"\n\t\t书库现状态如下:  \n");
			if(BK->BookNum != NULL)
				Traverse_BK(BK,BK->level);
			else
				save_printf(1,"\n书库为空");
			fprintf(fp,"\n\n");
			printf("\n\n");
			break;
		case 3:   //查找图书
			A_Search_Book();
			break;
		case 4:   //删除图书
			A_Delete_Book();
			save_printf(1,"\n\t\t书库现状态如下:  \n");
			if(BK->BookNum != NULL)
				Traverse_BK(BK,BK->level);
			else
				save_printf(1,"\n书库为空");
			fprintf(fp,"\n\n");
			printf("\n\n");
			break;
		case 5:   //查看全部图书
			Search_All_Book();
			break;	
		case 6:   //删除读者
			A_Delete_Reader();
			break;
		case 7:  //查看所有读者
			Search_All_Reader();
			break;
		case 0:  //返回系统登录界面
			fprintf(fp,"\n\t\t\t☆\tAdmin_menu-->menu \t☆\n\n");
			menu();
			break;
		default:
			save_printf(1,"\n\t您的操作有误，请重新选择(0→7):  ");
			goto choice;
			break;
	}
	save_printf("\n");
	system("pause");
	fprintf(fp,"\n\t\t\t☆\tAdmin_menu-->Admin_menu \t☆\n\n");
	Admin_menu();
}

/*-----------------------------    A_log_menu    ------------------------------*/

void A_log_menu(){//管理员登录函数
	save_printf(1, "\n\t请输入管理员密码:  ");
	int ti = 0;
	int x, y;
	int X, Y;
	string key;
	string temp[100];
	int i=0;
	char* str = (char*)malloc(sizeof(char*)*20);
	char ch;
	do{
		getxy(X, Y);
		key = "";
		while((ch = getch()) != 13){//接收键盘输入的任意长度的字符
			if(ch == '\b'){//处理 退格符
				getxy(x, y);
				if(x > X){
					gotoxy(x-1, y);
					fprintf(fp, "\\b");
					printf(" ");
					gotoxy(x-1, y);
					key = temp[--i];
				}
			}
			else {
				temp[i++] = key;
				key += ch;
				sprintf(str, "%c", ch);
				fprintf(fp, str);
				printf("*");
			}
		}
		fprintf(fp, "\n\n");
		printf("\n\n");
		if(key == "password"){
			save_printf(1, "\n\t登录成功!\n\n");
			system("pause");
			fprintf(fp, "\n\t\t\t☆\tA_log_menu-->Admin_menu \t☆\n\n");
			Admin_menu();
		}
		else{
			save_printf(1, "\n\t密码错误,登录失败。\n");
			ti++;
			if(ti!=3){
				sprintf(str, "\t您还有%d次机会,请重新输入密码:  ", 3-ti);
				save_printf(1, str);	
			}
		}
	}while(ti!=3 && key != "password");
	if(ti==3){
		save_printf(1,"\n\t密码错误次数过多,系统将在3秒后自动退出!\n");
		_sleep(1000);save_printf("\t\t\t★");
		_sleep(1000);save_printf("\t★");
		_sleep(1000);save_printf("\t★");
		fclose(fp);
		exit(0);
	}
}

/*-----------------------------    R_log_menu    ------------------------------*/

void R_log_menu(){//读者登录/注册菜单
	system("cls");
	system("color f9");
	get_time(1);
	save_printf("\n\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※****************登**录**注**册**界**面**************※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※          1: 登录                 2: 注册           ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※                  0: 返回系统界面                   ※\n");
	save_printf(  "\t   ※                                                    ※\n");
	save_printf(  "\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	int card, i = 0;
	char* key = (char*)malloc(sizeof(char*)*20);
	char* temp[100];
	char* str = (char*)malloc(sizeof(char*)*20);
	char s[2];
	char ch;
	int j, k, n=0;
	int X, Y, x, y;
	R_Result re;
	R_Record rx;
	choice:save_printf(1, "\n\t请输入您的选择:  ");
	save_gets(s);
	i = atoi(s);
	if(i==0 && (strcmp(s, "0")!=0)) i=3;
	switch(i){
		case 1://登录
			if(!Rr || Rr->ReaderNum == 0){
				save_printf(1, "\n\t馆内无注册读者，请返回并注册!");
				goto choice;
			}
			do{
				save_printf(1, "\n\t请输入您的卡号:  ");
				save_gets(s);
				card = atoi(s);
				if(card <= NULL || card > 9999999)
					save_printf(1, "\n\t输入有误，请重新输入(1→9999999)!\n");
			}while(card <= NULL || card > 9999999);
			re = Search_Reader(Rr, card);
			if(re.tag){
				i = 0;
				n = 0;
				do{					
					key = NULL;
					save_printf(1,"\n\t请输入您的密码:  ");
					getxy(X, Y);
					while((ch = getch()) != 13){
						if(ch == '\b'){
							getxy(x, y);
							if(x > X){
								gotoxy(x-1, y);
								fprintf(fp,"\\b");
								printf(" ");
								gotoxy(x-1, y);
								key = temp[--n];
							}
						}
						else{
							temp[n++] = key;
							key += ch;							
							fprintf(fp,"*");
							printf("*");
						}
					}


					fprintf(fp,"\n");
					printf("\n\n");
					if(key == re.pr->node[re.i].rec.PassWord){
						save_printf(1,"\n\t登录成功!\n\n");
						system("pause");
						fprintf(fp,"\n\t\t\t☆\tR_log_menu-->Reader_menu \t☆\n\n");
						Reader_menu(re.pr, re.i);
					}
					else{
						save_printf(1,"\n\t密码错误,登录失败。\n");
						i++;
						if(i!=3){
							sprintf(str, "\t您还有%d次机会,请重新输入密码:  ", 3-i);
							save_printf(1, str);	
						}
					}
				}while(i!=3);
				if(i==3){
					save_printf(1, "\n\t密码错误次数过多,系统将在3秒后自动退出!\n");
					_sleep(1000);save_printf("\t\t\t★");
					_sleep(1000);save_printf("\t★");
					_sleep(1000);save_printf("\t★");
					fclose(fp);
					exit(0);
				}
			}
			else
				save_printf(1, "\n\t馆内无该账号，请返回并注册!\n");
			break;
		case 2://注册
			i = 0;
			Init_Rrec(rx);
			do{
				save_printf(1,"\n\t请输入您的卡号:  ");
				save_gets(s);
				rx.card = atoi(s);
				if(rx.card <= NULL || rx.card > 9999999)
					save_printf(1, "\n\t输入有误，请重新输入(1→9999999)!\n");
			}while(rx.card <= NULL || rx.card > 9999999);
			re = Search_Reader(Rr,rx.card);
			if(re.tag){
				save_printf(1,"\n\t馆内已经该账号，请返回并重新选择!");
				goto choice;
			}
			else{
				n = 0;
				save_printf(1,"\n\t请输入您的密码:  ");
				getxy(X, Y);
				while((ch = getch()) != 13){
					if(ch == '\b'){
						getxy(x, y);
						if(x > X){
							gotoxy(x-1, y);
							fprintf(fp,"\\b");
							printf(" ");
							gotoxy(x-1, y);
							rx.PassWord = temp[--n];
						}
					}
					else{
						temp[n++] = rx.PassWord;
						rx.PassWord += ch;
						fprintf(fp, "*");
						printf("*");
					}
				}
				fprintf(fp, "\n");
				printf("\n");
				save_printf(1, "\n\t请输入您的姓名:  ");
				do{
					save_gets(rx.R_name[0]);
					j = strlen(rx.R_name[0]);
					if( j <= 0 || j > 20) 
						save_printf(1,"\n\t您输入的姓名有误，请重新输入(1→20字符):\t");
				}while(j <= 0 || j > 20);

				save_printf(1, "\n\t请输入您的手机号码:  ");
				do{
					save_gets(rx.tel);
					j = strlen(rx.tel);
					k = atoi(rx.tel);
					if( k <= 0 || j != 11) 
						save_printf(1,"\n\t您输入的手机号码有误，请重新输入(11位数字):\t");
				}while(k <= 0 || j != 11);
				
				i = Add_Reader(Rr,rx);
				if(i){
					printf("\n");
					fprintf(fp, "\n");
					save_printf(1, "\n\t\t注册成功...!\n");
				}
			}
			break;
		case 0:
			fprintf(fp, "\n\t\t\t☆\tR_log_menu-->menu \t☆\n\n");
			menu();
			break;
		default:
			save_printf(1, "\n\t您的操作有误，请重新选择(0→2):  ");
			goto choice;
			break;
	}
	system("pause");
	fprintf(fp, "\n\t\t\t☆\tR_log_menu-->R_log_menu \t☆\n\n");
	R_log_menu();
}

/*-----------------------------    menu    ------------------------------*/

void menu(){//主菜单
	system("cls");
	system("color 2F");
	char s[2];
	int i;
	printf("\t\t\t当前日期:  ");
	system("DATE [/T]");
	printf("\t\t\t当前时间:\t");
	system("TIME [/T]");
	save_printf("\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n");
	save_printf("\t   ※                    Welcome   to                    ※\n");
	save_printf("\t   ※                                                    ※\n");
	save_printf("\t   ※          图   书   管   理   系   统               ※\n");
	save_printf("\t   ※                                                    ※\n");
	save_printf("\t   ※                                    计算机学院      ※\n");
	save_printf("\t   ※                                                    ※\n");
	save_printf("\t   ※                                                    ※\n");
	save_printf("\t   ※                                                    ※\n");
	save_printf("\t   ※※※※※※※※※※※※※※※※※※※※※※※※※※※※\n\n");
	save_printf("\n\t\t\t★ 1: 管理员登录!\n\t\t\t★ 2: 读者登录/注册!\n\t\t\t★ 0: 退出系统!\n");
	save_printf(1,"\n\t请输入您的选择:  ");
	choice:save_gets(s);
	i = atoi(s);
	if(i==0 && (strcmp(s,"0")!=0)) i=4;
	switch(i){
		case 1:
			fprintf(fp,"\n\t\t\t☆\tmenu-->A_log_menu \t☆\n\n");
			A_log_menu();
			break;
		case 2:
			fprintf(fp,"\n\t\t\t☆\tmenu-->R_log_menu \t☆\n\n");
			R_log_menu();
			break;
		case 0:
			save_printf(1,"\n\t您确定要退出本系统？(YES: 1  NO: 0 )  ");
			save_gets(s);
			i = atoi(s);
			if(i){
				fclose(fp);
				_sleep(1000);save_printf("\t\t\t★");
				_sleep(1000);save_printf("\t★");
				_sleep(1000);save_printf("\t★");
				exit(0);
			}
			break;
		default:
			save_printf(1,"\n\t您的操作有误，请重新选择(0→2):  ");
			goto choice;
			break;
	}
	save_printf("\n");
	system("pause");
	fprintf(fp,"\n\t\t\t☆\tmenu-->menu \t☆\n\n");
	menu();
}

/*-----------------------------    main    ------------------------------*/

void main(){//主函数，只负责打开文件，及调用主菜单、初始化
	system("cls");
	if((fp = fopen("log.txt","w+"))==NULL){
		save_printf(1,"\n\t\n打开文件时发生错误!系统将自动退出!");
		_sleep(1000);save_printf("\t\t\t★");
		_sleep(1000);save_printf("\t★");
		_sleep(1000);save_printf("\t★");
		exit(1);
	}
	fprintf(fp,"\n\t\t\t☆\tmain-->menu \t☆\n\n");
	Init_Book(BK);	
	Init_Reader(Rr);
	menu();
}