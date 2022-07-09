```java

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

```