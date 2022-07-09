##从尾到头打印单链表
***
```java
//1.头插法倒序原单链表，再用辅助指针遍历打印
//2.利用栈
package com.Zkk666;
import java.util.Stack;
public class Zkk666{
    public static void reversePrint(HeroNode head){
        if(head.next==null){
            return;
        }
        Stack<HeroNode> stack = new Stack<HeroNode>();
        HeroNode cur= head.next;
        while (cur!=null){
            stack.push(cur);
            cur = cur.next;
        }
        while (stack.size()>0){
            System.out.println(stack.pop());
        }
    }
}
```