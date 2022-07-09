##查找单链表倒数第k个节点
***
```java
//先遍历得到总长度length
//再遍历length-k
public class Zkk666{
    public static HeroNode findLastIndexNode(HeroNode head,int index){
        if(head==null){
            return null;
        }
        int size = getLength(head);
        if(index<=0||index>size){
            return null;
        }
        HeroNode cur= head.next;
        for(int i =0 ;i<size-index;i++){
            cur = cur.next;
        }
        return cur;
    }
}
```