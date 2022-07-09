##查找单链表中有效节点的个数
***
```java
public class Zkk{
    public static int getLenth(HeroNode head){
        if(head.next==null){
            return 0;
        }
        int length= 0;
        HeroNode cur= head.next;
        while (cur!=null){
            length++;
            cur= cur.next;
        }
        return length;
    }
}
```