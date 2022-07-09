```java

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
	B_Result r;   //查找结果类
	while(p && !found){
		i = Search_BK(p, k);    //先在节点中找到索引再在树中找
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
	return r;  //返回的是查找结果类对象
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

```