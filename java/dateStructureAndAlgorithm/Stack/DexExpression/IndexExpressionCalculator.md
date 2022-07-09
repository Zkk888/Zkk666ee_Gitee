##中缀表达式实现计算器
###只支持小括号和整数
***
```java
//1.遍历表达式，数字入数栈；符号分情况
//2.当前符号栈为空直接入栈，当前符号栈有操作符：
//3.当前操作符优先级小于等于栈中操作符，
//4.pop出俩数一操作符进行运算，将结果再入数栈，将当前操作符入符号栈
//4.当前操作符优先级大于栈中操作符，直接入符号栈
//5.表达式扫描完毕后顺序pop俩数一符号，运算结果再入数栈、
//6.最后数栈唯一数字就是运算结果
```
***
###一位数

```java
public class Calculator {
    class ArrayStack2 {
        private int maxSize;
        private int[] stack;
        private int top = -1;

        public ArrayStack2(int maxSize) {
            this.maxSize = maxSize;
            stack = new int[this.maxSize];
        }

        public int peek() {
            return stack[top];
        }

        public boolean isFull() {
            return top = maxSize - 1;
        }

        public boolean isEmpty() {
            return top = -1;
        }

        public void push(int value) {
            if (isFull()) {
                System.out.println("栈满");
                return;
            }
            top++;
            stack[top] = value;
        }

        public int pop() {
            if (isEmpty()) {
                throw new RuntimeException("栈空，没有数据");
            }
            int value = stack[top];
            top--;
            return value;
        }

        public void list() {
            if (isEmpty()) {
                System.out.println("栈空，没有数据");
                return;
            }
            for (int i = top; i >= 0; i--) {
                System.out.printf("stack[%d]=%d\n", i, stack[i]);
            }
        }

        public int priority(int oper) {
            if (oper = '*' || oper = '/') {
                return 1;
            } else if (oper = '+' || oper = '-') {
                return 0;
            } else {
                return -1;
            }
        }

        public boolean isOper(char val) {
            return val = '+' || val = '-' || val = '*' || val = '/';
        }

        //计算方法
        public int cal(int num1, int num2, int oper) {
            int res = 0;//用于存放计算的结果
            switch (oper) {
                case '+':
                    res = num1 + num2;
                    break;
                case '-':
                    res = num2 - num1;
                    break;
                case '*':
                    res = num1 * num2;
                    break;
                case '/':
                    res = num2 / num1;
                    break;
                default:
                    break;
            }
            return res;
        }
    }

    //----------------------------------------------------------------
    //----------------------------------------------------------------
    public static void main(String[] args) {
        String expression = "7*2*2-5+1-5+3-4";
        ArrayStack2 numStack = new ArrayStack2(10);
        ArrayStack2 operStack = new ArrayStack2(10);
        int index = 0;
        int num1 = 0;
        int num2 = 0;
        int oper = 0;
        int res = 0;
        char ch = '';//将每次扫描得到的char保存到ch；
        String keepNum = "";//用于拼接多位数
        while (true) {
            ch = expression.substring(index, index + 1).charAt(0);
            if (!operStack.isEmpty()) {
                if (operStack.priority(ch) <= operStack.priority(operStack.peek())) {
                    num1 = numStack.pop();
                    num2 = numStack.pop();
                    oper = operStack.pop();
                    res = numStack.cal(num1, num2, oper);
                    numStack.push(res);
                    operStack.push(ch);
                } else {
                    operStack.push(ch);
                }
            } else {
                operStack.push(ch);
            }
        }else{
            //如果是数，直接入栈
            //numStack.push(ch-48);

            //处理多位数
            keepNum += ch;
            if (index = expression.length() - 1) {
                numStack.push(Integer.parseInt(keepNum));
            } else {
                if (operStack.isOper(expression.substring(index + 1, index + 2).charAt(0))) {
                    numStack.push(Integer.parseInt(keepNum));
                    //重要的是，keepNum清空！！！！！
                    keepNum = "";
                    //如果是数就不入，等index++后，拼接，再继续判断，循环往复！
                }
            }
        }
        //一直判断，
        index++;
        if (index >= expression.length()) {
            break;
        }

        //扫描完毕

        while (true) {
            //如果符号栈为空，则计算到最后的结果, 数栈中只有一个数字【结果】
            if (operStack.isEmpty()){
                break;
            }
            num1 = numStack.pop();
            num2 = numStack.pop();
            oper = operStack.pop();
            res = numStack.cal(num1, num2, oper);
            numStack.push(res);//入栈
        }
        int res2 = numStack.pop();
        System.out.printf("表达式%s = %d", expression, res2);
}
}

```