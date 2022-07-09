##环形队列
front指向第一个元素<br/>
rear指向最后一个元素的后一个位置<br/>
队满：(rear+1) % maxSize = front<br/>取模法解决第几圈
队空：front = rear<br/>
队中有效个数：(rear + maxSize - front) % maxSize<br/>
*****

```java
package com.Zkk666.queue;

import java.util.Scanner;

public class CircleArrayQeueueDemo {
    public static void main(String[] args){
        System.out.println("测试数组模拟环形队列案例");
        CircleArray queue = new CircleArray(4);//有效长度是3
        char key= '';
        Scanner scanner= new Scanner(System.in);
        boolean loop = true;
        while (loop){
            System.out.println("s(show): 显示队列"); 
            System.out.println("e(exit): 退出程序");
            System.out.println("a(add): 添加数据到队列"); 
            System.out.println("g(get): 从队列取出数据");
            System.out.println("h(head): 查看队列头的数据");
            key = scanner.next().charAt(0);// 接收一个字符
            switch (key){
                case's':
                    queue.showQueue();
                    break;
                case 'a':
                    System.out.println("输出一个数");
                    int value = scanner.nextInt();
                    queue.addQueue(value);
                    break;
                case 'g':
                    try{
                        int res = queue.getQueue();
                        System.out.println("取出的数据是%d\n",res);
                    }catch (Exception e){
                        System.out.println(e.getMessage());
                    }
                    break;
                case 'h':
                    try {
                        int res = queue.headQueue();
                        System.out.println("队头的数据是%d\n",res);
                    }catch (Exception e){
                        System.out.println(e.getMessage());
                    }
                break;
                case 'e':
                    scanner.close();//记得关闭扫描器
                    loop= false;
                    break;
                default:
                    break;
            }
        }
        System.out.println("程序退出");
    }
}
```

```java
class CircleArray{
    private int maxSize;
    private int front;
    private  int rear;
    private int[] arr;
    public CircleArray(int arrMaxSize){
        maxSize= arrMaxSize;
        arr= new int[maxSize];
    }
    public boolean isFull(){
        return (rear+1) % maxSize == front;//一步到位
    }
    public boolean isEmpty(){
        return rear == front;
    }
    public addQueue(int n){
        if(isFull()){
            System.out.println("队列满");
            return;
        }
        arr[rear]= n;
        rear = (rear+1) % maxSize; 
    }
    public int getQueue(){
        if(isEmpty()){
            throw new RuntimeException("队空");
        }
        int value = arr[front];
        front = (front + 1) % maxSize;
        return value;
    }
    public void showQueue() {
        if (isEmpty()) {
            System.out.println("队空");
            return;
        }
        for(int i = 0;i<front+size();i++){
            System.out.println(("arr[%d]=%d\n"),i % maxSize, arr[i % maxSize]);
        }
    }
    public int size(){
        return (rear + maxSize -front) % maxSize;
    }
    public int headQueue() {
        if (isEmpty()) {
            throw new RuntimeException("队空");
        }
        return arr[front];
        //显示不取出
    }
}
```