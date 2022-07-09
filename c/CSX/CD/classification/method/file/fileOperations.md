```java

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
```