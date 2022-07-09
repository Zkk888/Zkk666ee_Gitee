##链队列
```java
链式队列就不需要考虑空间利用的问题，因为链式队列本身就是实时申请空间。因此，这可以算作是链式队列相比顺序队列的一个优势。
不申请空间就当辅助指针用

#include <stdio.h>
#include <stdlib.h>
typedef struct QNode{
    int data;
    struct QNode * next;
}QNode;
QNode * initQueue(){
    QNode * queue=(QNode*)malloc(sizeof(QNode));
    queue->next=NULL;
    return queue;
}
//有头节点
QNode* enQueue(QNode * head){
      int data;
      QNode* rear;
      rear = head;
    printf("输入添加的数字,输入0退出:");
    scanf("%d", &data);
    while(data!=0){
      QNode * enElem=(QNode*)malloc(sizeof(QNode));
      enElem->data=data;
      enElem->next=NULL;
      rear->next=enElem;
      rear=enElem;
      scanf("%d" , &data);
    }
    //使用尾插法向链队列中添加数据元素
    return head;
}
QNode* DeQueue(QNode * head){
    if (head->next==NULL) {
        printf("\n队列为空");
        return head;
    }
    QNode* rear;
    rear=head;
    while(rear->next!=NULL){
      rear=rear->next;
    }
    QNode * p=head->next;
    while(rear!=p){
            printf("%d ",p->data);
            p=p->next;
    }
    printf("%d ",rear->data);
    free(p);  //rear==p时只剩头节点，直接free，因为头节点没data
    return head;
}
int main() {
    QNode * queue;
    queue=initQueue();//创建头结点
    //向链队列中添加结点，使用尾插法添加的同时，队尾指针需要指向链表的最后一个元素
    queue=enQueue(queue);
    //入队完成，所有数据元素开始出队列
    queue=DeQueue(queue);

    return 0;
}

```