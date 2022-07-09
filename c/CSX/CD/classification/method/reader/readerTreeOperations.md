```java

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

```