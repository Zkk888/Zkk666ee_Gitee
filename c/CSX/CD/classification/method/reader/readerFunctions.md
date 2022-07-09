```java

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
```