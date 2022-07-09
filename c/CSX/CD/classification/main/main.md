```java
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
```