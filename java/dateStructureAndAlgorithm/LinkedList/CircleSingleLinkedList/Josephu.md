Josephu 问题为：设编号为1，2，… n的n个人围坐一圈，
约定编号为 k（1<=k<=n）的人从 1 开始报数，
数到 m 的那个人出列，它的下一位又从 1 开始报数，
数到 m 的那个人又出列，依次类推，直到所有人出列为止，
由此产生一个出队编号的序列

```java
//1.创建单向环形链表（有了头指针first）
//2   addBoy()、showBoy()一开始就定义两个指针(不断后移curBoy最后使之成为尾指针）
//3.  countBoy()创建辅助指针helper指向尾节点

//1.!!!核心！！！就是第k个同学开始数，数到m的同学出圈
//2.first和helper先移动k-1次，再移动m-1次(一个curBoy就可以固定首尾)
//3.first指向节点出圈（出圈后无指针指向，first指向了下一个节点…… 最后被回收）
```
****

```java
package com.Zkk666;

public class Josepfu {
    public static void main(String[] args) {
        CircleSingleLinkedList circleSingleLinkedList = new CircleSingleLinkedList();
        circleSingleLinkedList.addBoy(125);
        circleSingleLinkedList.showBoy();
        circleSingleLinkedList.countBoy(10, 20, 125);
    }
}

class CircleSingleLinkedList {
    private Boy first = null;

    public void addBoy(int nums) { //我也可以直接传参Boy类！！！！！！！！！！！！！！！
        if (nums < 1) {
            System.out.println("nums值不正确");
            return;
        }
        Boy curboy = null;
        for (int i = 1; i <= nums; i++) {
            Boy boy = new Boy(i);
            if (i == 1) {
                first = boy;
                first.setNext(first);
                curboy = first;
            } else {
                //____________________________
                curboy.setNext(boy);
                boy.setNext(first);
                curboy = boy;
                //!!!最厉害！！！(first不动curboy动)
                //____________________________
            }
        }
    }

    public void showBoy() {
        if (first == null) {
            System.out.println("没有任何小孩");
            return;
        }
        Boy curBoy = first;
        while (true) {
            System.out.printf("小孩的编号%d\n", curBoy.getNo());
            if (curBoy.getNext() == first) {
                break;
            }
            curBoy = curBoy.getNext();
        }
    }

    public void countBoy(int startNo, int countNum, int nums) {
        if (first == null || startNo < 0 || startNo > nums) {
            System.out.println("参数输入有误，重来");
            return;
        }
        Boy helper = first;
        //_____________________________________
        while (true) {
            if (helper.getNext == first) {
                break;
            }
            helper = helper.getnext();
        }
        //经典遍历
        //______________________________________
        for (int j = 0; j < startNo - 1; j++) {
            first = first.getNext();
            helper = helper.getNext();
        }
        while (true) {
            if (helper == first) {
                break;
            }
            for (int j = 0; j < countNum - 1; j++) {
                first = first.getNext();
                helper = helper.getNext();
            }
            System.out.printf("小孩%d出圈", first.getNo());
            first = first.getNext();
            helper.setNext(first);
        }
        System.out.printf("最后留在圈中的小孩编号%d\n", first.getNo());
    }
}

class Boy {
    private int no;
    private Boy next;

    public Boy(int no) {
        this.no = no;
    }

    public int getNo() {
        return no;
    }

    public void setNo(int no) {
        this.no = no;
    }
    public Boy getNext() {
        return next;
    }
    public void setNext(Boy next) {
        this.next = next;
    }
}
```