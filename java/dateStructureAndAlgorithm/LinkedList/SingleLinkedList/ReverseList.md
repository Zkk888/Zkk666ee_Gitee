##反转单链表
***
```java
//头插法：遍历一个链表的节点，每遍历一个节点都将其插在新定义链表的头部，但head(指向头节点的指针)不变
//head.next指向第一个指针！！！！！！！！！！！！！！
public class Zkk666{
    public static void reverseList(HeroNode head){
        if(head.next==null||head.next.next==null){
            return;
        }
        HeorNode cur = head.next;
        HeadNode next = null;//写到后面返回来写这个
        HeroNode reverseHead = new HeroNode(0,"","");
        while (cur!=null){
            next = cur.next;
            cur.next = reverseHead.next;
            reverseHead.next = cur;
            cur = next;
        }
        head.next = reverseHead.next;
    }
}
```