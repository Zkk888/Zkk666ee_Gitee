```java
1.junit
        为了应付这种测试的需求，我们就需要使用 junit 测试框架来进行测试工作。
        首先下载 jar 包: 放在右上角的 junit-4.9.jar， 导入到项目中。
        然后创建 TestCase1类，并创建一个方法：
@Test
public void testSum1() {
        int result = SumUtil.sum1(1, 2);
        Assert.assertEquals(result, 3);
        }
        它是由 @Test 进行了注解，表示这个方法是一个测试方法
        Assert.assertEquals(result, 3); 表示对 result 数值的期待是 3，如果是其他数值，就无法通过测试。
2.运行方式
        与main方法运行不一样，运行测试用例的时候，需要选择 Run As -> JUnit Test 方式
3.现在回过头来看 junit 解决的main 的问题 中的2个问题
        1. 新增加的测试，对原来的测试没有影响
        2. 如果测试失败了，会立即得到通知
4.before & after
@Before @After 也是常见的测试框架注解，分别用来在测试开始之前做的事情，和结束之后做的事情。
5.关于 Assert的用法，除了举例里的判断数字是否相等，还可以判断boolean, 是否是null ，是否是相同对象等等常见逻辑。
```
```java
1.在 入门教程 中，讲解的是对一个工具类 SumUtil 的测试类 TestCase1.
        如果有很多工具类需要被测试，那么就会有 TestCase2, TestCase3, TestCase4,
        如果不得不挨个去执行这些单独的测试类，也是比较麻烦的，所以就有了 TestSuite的概念
```
```java
1.前面的教程是用独立的jar包做的，现在讲讲 maven 里要用怎么做。
        关键就是 pom.xml 了，加上junit的就好了。。。
<dependency>
<groupId>junit</groupId>
<artifactId>junit</artifactId>
<version>4.3.1</version>
<scope>test</scope>
</dependency>
2.
```