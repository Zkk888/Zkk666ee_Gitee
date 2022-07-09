##单向链表
如果存在要操作的结果，则不操作（boolean flag ）



```java
1.java对象引用就是c阉割的指针
```
*******
```java
package com.Zkk666.linkedlist;
public class SingleLinkedListDemo{
    public static void main(String[] args){
        HeroNode hero1 = new HeroNode(1, "宋江", "及时雨"); 
        HeroNode hero2 = new HeroNode(2, "卢俊义", "玉麒麟");
        HeroNode hero3 = new HeroNode(3, "吴用", "智多星");
        HeroNode hero4 = new HeroNode(4, "林冲", "豹子头");
        SingleLinkedList singleLinkedList= new SingleLinkedList();
//___________________________________________________________________________
        singleLinkedList.add(hero1); 
        singleLinkedList.add(hero4); 
        singleLinkedList.add(hero2); 
        singleLinkedList.add(hero3);
//____________________________________________________________________________
        //加入按照编号的顺序 
        singleLinkedList.addByOrder(hero1); 
        singleLinkedList.addByOrder(hero4);
        singleLinkedList.addByOrder(hero2);
        singleLinkedList.addByOrder(hero3);
        singleLinkedList.list();
        HeroNode newHeroNode = new HeroNode(2,"小卢","玉麒麟");
        singleLinkedList.update(newHeroNode);
        System.out.println("修改后的链表情况");
        singleLinkedList.list();
        singleLinkedList.del(1);
        singleLinkedList.del(4);
        System.out.println("删除后的链表情况");
        singleLinkedList.list();
    }
}
```
************
```java
class SingleLinkedList {
    private HeroNode head = new HeroNode(0, "", "");
    public void add(HeroNode heroNode) {
        HeroNode temp = head;//经典辅助指针，从头节点开始
        while (true) {
            if (temp.next == null) {
                break;
            }
            temp = temp.next;
        }
        temp.next = heroNode;
    }
//_______________________________________________________________________
    public void addByOrder(HeroNode heroNode) {
        HeroNode temp = this.head;
        boolean flag= false;
        while (true){
            if(temp.next==null){
                break;
            }
            if(temp.next.no>heroNode.no){
                break;
            }else if(temp.next.no== temp.no){
                flag=true;
            }
            temp= temp.next;
        }
        if (flag) {
            System.out.printf("准备插入的编号 %d 已经存在了，不能插入\n", heroNode.no);
        } else {
            heroNode.next = temp.next;
            temp.next = heroNode;
        }
    }
//____________________________________________________________________
//都是用while(true)整体分类判断
//再用设置的flag去在自己想要的条件下执行操作
    public void updata(HeroNode newHeroNode) {
        if (this.head.next == null) {
            System.out.println("链表空");
        }
        HeroNode temp = this.head;
        boolean flag = false;
        while(true) {
            if (temp == null) {
                System.out.println("遍历完成");
                break;
            }
            if (temp.no == newHeroNode.no) {
                flag = true;
                break;
            }
            temp = temp.next;
        }
        if (flag) {
            temp.name = newHeroNode.name;
            temp.nickname = newHeroNode.nickname;
        } else {
            System.out.printf("没找到编号为%d的节点", newHeroNode);
        }
    }
//________________________________________________________________
    //都是用while(true)整体分类判断
    //再用设置的flag去在自己想要的条件下执行操作
    public void del(int no) {
        HeroNode temp = this.head;
        boolean flag = false;
        while(true) {
            if (temp.next == null) {
                System.out.println("没找到");
                break;
            }
            if (temp.next.no == no) {
                flag = true;
                break;
            }
            temp = temp.next;
            if (flag) {
                temp.next = temp.next.next;
            } else {
                System.out.printf("编号为%d的节点不存在", no);
            }
        }
    }
//__________________________________________________________________________
//都是用while(true)整体分类判断
//再用设置的flag去在自己想要的条件下执行操作
    public void showlist() {
        HeroNode temp = this.head.next;
        if (this.head.next == null) {
            System.out.println("链表为空");
        }
        while(temp != null) {
            System.out.println(temp);
            temp = temp.next;
        }
    }
}


class HeroNode {
    public int no;
    public String name;
    public String nickname;
    public HeroNode next;

    public HeroNode(int no, String name, String nickname) {
        this.no = no;
        this.nickname = nickname;
        this.name = name;
    }
                //经典重写
    public String toString() {
        return "HereNode[no=" + this.no + ",name=" + this.name + ",nickname=" + this.nickname + "]";
    }
}

```