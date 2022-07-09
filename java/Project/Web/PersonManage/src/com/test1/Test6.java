package com.test1;

public class Test6 {
	
	
	public static void main(String[] args) {
//		int i=80;
//		String s1=String.valueOf(i<100? 90:100);
//		String s2=String.valueOf(i<100? 90:100.0);
//		System.out.println(s1.equals(s2));
		int a=2,b=3;
		
//		a=a+b;
//		b=a-b;//b=a+b-b;
//		a=a-b;//a=a+b-a;
//		
		//^ a^a=0       a^0=a
		a=a^b;
		b=a^b;//a^b^b
		a=a^b;//a^b^a
		
		
		System.out.println(a);
		System.out.println(b);
	}
}





//当你使用三元运算符，两边的操作数的类型不一致的时候，这就涉及到三元操作符的转换规则：
//
//1.若果两个操作数不可转换，则不做转换，返回值为Object类型。
//
//2.若两个操作数是明确类型的表达式（比如变量），则按照正常的二进制数字来转换。int类型转换为long类型，long类型转换成float类型。
//
//3.若两个操作数中有一个是数字S，另外一个是表达式，且其类型为T，那么，若数字S在T的范围内，则转换为T类型；若S超过了T的范围，则T转换为S类型。
//
//4.若两个操作数字都是直接数字。则返回值类型为范围较大者。
//public class Test6 {
//	public static void main(String[] args) {
//		System.out.println(10.00-9.60);
//	}
//}
//计算中浮点数有可能是不精确的，它只能无限接近准确值，而不能完全准确。
//对于精确的值，最好用int ,long的整形变量。


//switch支持的数据类型：
//基本数据类型：byte, short, char, int
//
//包装数据类型：Byte, Short, Character, Integer
//
//枚举类型：Enum  
//例： enum Day {
//   	MONDAY, TUESDAY, WEDNESDAY,
//    	THURSDAY, FRIDAY, SATURDAY, SUNDAY
//}
//字符串类型：String（Jdk 7+ 开始支持）