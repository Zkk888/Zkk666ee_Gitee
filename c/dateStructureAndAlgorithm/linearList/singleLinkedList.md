##单链表
```java
1.头节点，头指针，首元节点（同类型的指针头指针指向头节点，头节点（没有data）的结构体成员指针next指向首元节点）
2.只有同类型的指针才能指向该类型对象，存储该对象的地址
3.现在才理解p->p.next（中间的节点没有名称，只有上一个节点的成员指针指向他，我要调用这个节点(CURD)不能利用上一个节点，因为上一个节点还得利用上上一个节点，所以最好的方法就是辅助指针）
4.c p->p.next    java  p=p.next
5.指针指向指针用=
6.说到底是对指针法调用变量的不熟悉
```

```java
#include<stdio.h>
#include<stdlib.h>
#define NULL 0



typedef struct node
{
      int data;
      struct node* next;
}linkList;
//头插法建立带头结点的链表
linkList* createLinkList()
{
      int x;
      linkList* head;
      linkList* p;
      head = (linkList*)malloc(sizeof(linkList));
      head->next=NULL;
      printf("请输入数据直到0结束\n");
      scanf("%d\n",&x);
      while(x!=0){
            p=(linkList*)malloc(sizeof(linkList));  //反正又不用p调用节点
            p->data = x;
            p->next = head->next;
            head->next = p;
            scanf("%d\n",&x);
      }
      return head;
}
//尾插法
linkList* creatLinkListW()
{
      linkList* head;
      linkList* p;
      linkList* tail;
      head = (linkList*)malloc(sizeof(linkList));
      head->next = NULL;
      tail = head;   //辅助指针
      int x;
      printf("请输入数据直到0结束\n");
      scanf("%d\n",&x);
      while(x!=0){
             p=(linkList *)malloc(sizeof(linkList));
             p->data = x;
             tail->next = p;  //本质就是利用指向head的指针tail调用head的结构体成员next指针(以指针的方式调用变量，以前是变量名的方式调用变量),使next指向p
             tail = p;
             p->next = NULL;  //或者tail->next = NULL;
             scanf("%d\n" ,&x);
      }
      return head;
}

//遍历链表
void linkTravel(linkList *head){
    linkList *p =head->next;  //头节点无数据
    while(p!=NULL){
        printf("%d\n",p->data);
        p=p->next;  //使p指向下一个节点，下一个节点的调用方式是指针法p->next
    }
}
int linkListLength(linkList *head){
    linkList *p = head;
    int j=0;
    while(p->next!=NULL){
        p=p->next;
        j++;
    }
    return j;
}
linkList *getDataLinkList(linkList *head,int i){
    linkList *p;
    int j=0;
    if(i<=0) return NULL;
    p= head;
    while(p->next !=NULL&&j<i){
        p=p->next;
        j++;
    }
    if(i==j) return p;
    return NULL;
}
linkList *serachLinkList(linkList *head,int key){
    linkList *p;
    p=head->next;
    while(p!=NULL){
        if(p->data !=key){
            p=p->next;
        }else{ break;}

    }
    return p;
}
void insertBefore(linkList *head,int key,int x){
    linkList *p,*k,*q;
    q= head;
    k=getDataLinkList(head,key);
    p=(linkList *)malloc(sizeof(linkList));
    p->data=x;
    while(q->next !=k){
        q=q->next;
    }
    p->next =q;
    q->next =p;
}
void deleteAfter(linkList *head,int x)
{
    linkList *p,*r;
    p=getDataLinkList(head,x);
    r =p->next;
    p->next=r->next;
    free(r);

}
void SetNull(linkList *head){
    linkList *r;
    while(head->next!=NULL){
        r=head->next;
        head->next=r->next;
        free(r);
    }
}
int main()
{
      linkList* p = createLinkList();
      linkTravel(p);
      return 0;
}









```