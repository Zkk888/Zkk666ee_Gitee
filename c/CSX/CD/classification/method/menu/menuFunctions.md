```java

/*---------------------六、全部菜单函数------------------------*/

void main();//主函数
void menu();//主菜单
void Reader_menu(Reader &T, int i);//读者服务菜单
void Admin_menu();//管理员管理菜单
void R_log_menu();//读者登录/注册界面
void A_log_menu();//管理员登录界面(不允许注册)

```
```java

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

```