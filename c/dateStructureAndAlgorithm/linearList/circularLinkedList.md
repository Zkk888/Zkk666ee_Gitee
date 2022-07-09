##循环链表
###Josephu
约瑟夫环: 从第i个人开始数，数m次，恰好数到m的人出圈，形成出圈序列
```java

约瑟夫环: 从第i个人开始数，数m次，恰好数到m的人出圈，形成出圈序列

#include<stdio.h>
#include<stdlib.h>

        //设置节点
typedef struct node
{
     int no;
     struct node *next;
}Josephu;
//没有头节点
Josephu* createLinkedList(n)
{
      Josephu* head;
      Josephu* helper;
      Josephu* p;
      int i;
      head = (Josephu*)malloc(sizeof(Josephu));
      head->next = head;
      head->no = 0;
      helper = head;
      for(i=1 ; i<=n-1 ; i++){
            p = (Josephu*)malloc(sizeof(Josephu));
            p->no = i;
            helper->next=p;
            p->next = head;
            helper = p;
      }
      return head;
}

void josePhu()
{
      int success=1;
      int startNo;
      int countNum;
      int n;
      int i;
      Josephu *first;
      Josephu *last;
      Josephu *helper;
      printf("创建节点的个数");
      scanf("%d" , &n);
      Josephu * head = createLinkedList(n);

      printf("从第几个小孩开始");
      scanf("%d", &startNo);
      printf("数几下");
      scanf("%d" ,&countNum);
      
      first=head;
      last = head;
      
      //先让last指向最后一个节点
      while((last->no)!=(n-1)){
            last = last->next;  
      }
      //last和first先移动i次
      for(i=1;i<=startNo-1;i++){
            first = first->next;
            last = last->next;
      }

      while(success){
            if(last==first){   //最后必然剩一个人在圈里
                  break;    
                  }
        //last和first再移动m次
            for(i=1;i<=countNum-1;i++){
                  first = first->next;
                  last = last->next;
                  }
            //开始出圈
            printf("节点%d出圈\n", first->no);
            last->next = first->next;
            first = first->next;
      }
      printf("最后留在圈中的是%d" ,first->no );

}
int main()
{
      josePhu();
      return 0;
}
```