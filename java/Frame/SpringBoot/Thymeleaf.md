##Thymeleaf
````java
1.什么是 thymeleaf
        thymeleaf 跟 JSP 一样，就是运行之后，就得到纯 HTML了。 区别在与，不运行之前， thymeleaf 也是 纯 html ...
        所以 thymeleaf 不需要 服务端的支持，就能够被以 html 的方式打开，这样就方便前端人员独立设计与调试, jsp 就不行了， 不启动服务器 jsp 都没法运行出结果来。
2.thymeleaf 可以配合 Servlet 运行，但是比较常见的是配合 springboot 来运行。 当然本质上也是配合springboot 里的 springmvc 来运行的，毕竟 springboot 本身就是个老鸨，干活的还是 springmvc。
3.
        pom.xml
        修改 pom.xml, 增加了对 thymeleaf 的支持。

<dependency>
<groupId>org.springframework.boot</groupId>
<artifactId>spring-boot-starter-thymeleaf</artifactId>
</dependency>

4.增加个控制器
        很简单，访问地址 hello, 跳转到 hello.html ，并带上数据 "name"， 其值是 "thymeleaf"

        package com.how2java.springboot.web;
import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.RequestMapping;

@Controller
public class HelloController {

    @RequestMapping("/hello")
    public String hello(Model m) {
        m.addAttribute("name", "thymeleaf");
        return "hello";
    }
}
5.hello.html
        在 resources 下新建目录 templates, 然后新建文件 hello.html
        注： 并不是在 webapp下，这点和 jsp 不一样
        hello.html 做了如下事情：
        1. 声明当前文件是 thymeleaf, 里面可以用th开头的属性

        <html xmlns:th="http://www.thymeleaf.org">



        2. <head> 内容和普通 html 并无二致，略过

        3. 把 name 的值显示在当前 p里，用的是th开头的属性: th:text, 而取值用的是 "${name}" 这种写法叫做 ognl，额。。。什么意思呢。。。就是跟EL表达式一样吧。 这样取出来放进p 里，从而替换到 原来p 标签里的 4个字符 "name" .

        <p th:text="${name}" >name</p>


        用这种方式，就可以把服务端的数据，显示在当前html里了。 重要的是： 这种写法是完全合法的 html 语法，所以可以直接通过浏览器打开 hello.html,也是可以看到效果的， 只不过看到的是 "name", 而不是 服务端传过来的值 "thymeleaf"。

        4. 字符串拼写。 两种方式，一种是用加号，一种是在前后放上 ||, 显然第二种方式可读性更好。
        <p th:text="'Hello！ ' + ${name} + '!'" >hello world</p>
        <p th:text="|Hello！ ${name}!|" >hello world</p>
        这两种方式都会得到： hello thymeleaf。

6.application.properties
        application.properties
        #thymeleaf 配置
        spring.thymeleaf.mode=HTML5
        spring.thymeleaf.encoding=UTF-8
        spring.thymeleaf.content-type=text/html
        #缓存设置为false, 这样修改之后马上生效，便于调试
        spring.thymeleaf.cache=false
        #上下文
        server.context-path=/thymeleaf
````
##URL
```java
1.css 文件
        在 webapp 目录下新建 css 目录，然后新建 style.css 文件
2.js 文件
        在 webapp 目录下新建 js 目录，然后新建 thymeleaf.js 文件
3.修改 hello.html
        通过 th:href="@{/static/css/style.css}" 和 th:src="@{/static/js/thymeleaf.js}" 引入 css 和 js 文件

        <link rel="stylesheet" type="text/css" media="all" href="../../webapp/static/css/style.css" th:href="@{/static/css/style.css}"/>
        <script type="text/javascript" src="../../webapp/static/js/thymeleaf.js" th:src="@{/static/js/thymeleaf.js}"></script>


        注意几点：
        1. 使用 @这种方式引入，在渲染后的html 里会自动生成 上下文路径，既如图所示的 /thymeleaf 这个路径
        2. 如果使用浏览器直接打开当前的 hello.html, 依然可以看到css 和 js 效果，因为如下代码起作用：

        href="../../webapp/static/css/style.css"
        src="../../webapp/static/js/thymeleaf.js"


        所以这样就非常方便前端开发和测试
        3. 在header标签里有这么一段：

        <script>
            testFunction();
        </script>

        用以表示访问thymeleaf.js里的 testFunction函数
```
##表达式
```java
1.Product类
        准备实体类，用于页面上显示数据
2.  TestController
        控制器里准备数据，然后映射 /test 路径，返回到test.html中
        准备了 一个html片段和 一个 Product对象。
3.test.html
        test.html 把控制器中准备的数据展示出来
        1. 转义和非转义的html
<p th:text="${htmlContent}" ></p>
<p th:utext="${htmlContent}" ></p>

        2. 获取对象属性的两种方式，这里可以直接调用方法了
<p th:text="${currentProduct.name}" ></p>
<p th:text="${currentProduct.getName()}" ></p>

        3. 使用 *{} 方式显示当前对象的属性
<div class="showing" th:object="${currentProduct}">
<h2>*{}方式显示属性</h2>
<p th:text="*{name}" ></p>
</div>

        4. 算数运算，这里之演示了加法，其他的减法，乘法什么的略过不表
<p th:text="${currentProduct.price+999}" ></p>
```
##包含
```java
1.在页面底部可以看到如图所示的版权信息，这个版权信息就是包含另一个页面的内容而来的。
        include.html
        新建一个 include.html 文件，然后里面用 th:fragment 标记代码片段。
        footer1 是 不带参数的
        footer2 是带参数的
        这两种情况也是包含业务经常会用到的做法
<html xmlns:th="http://www.thymeleaf.org">
<footer th:fragment="footer1">
<p >All Rights Reserved</p>
</footer>
<footer th:fragment="footer2(start,now)">
<p th:text="|${start} - ${now} All Rights Reserved|"></p>
</footer>
</html>
2.test.html
        使用的时候就按照如下方式：

<div th:replace="include::footer1" ></div>
<div th:replace="include::footer2(2015,2018)" ></div>


        就达到了包含的效果，其中第二种可以传参。
        除了th:replace， 还可以用th:insert, 区别：
        th:insert ：保留自己的主标签，保留th:fragment的主标签。
        th:replace ：不要自己的主标签，保留th:fragment的主标签。
```
##条件
```java
1.TestController
        增加一个布尔值数据，并且放在model中便于视图上获取
        boolean testBoolean = true;

2.        test.html
        Thymeleaf 的条件判断是 通过 th:if 来做的，只有为真的时候，才会显示当前元素

<p th:if="${testBoolean}" >如果testBoolean 是 true ，本句话就会显示</p>



        取反可以用not, 或者用th:unless.

<p th:if="${not testBoolean}" >取反 ，所以如果testBoolean 是 true ，本句话就不会显示</p>
<p th:unless="${testBoolean}" >unless 等同于上一句，所以如果testBoolean 是 true ，本句话就不会显示</p>



        除此之外，三元表达式也比较常见

<p th:text="${testBoolean}?'当testBoolean为真的时候，显示本句话，这是用三相表达式做的':''" ></p>

3.关于真假判断
        不只是布尔值的 true 和 false, th:if 表达式返回其他值时也会被认为是 true 或 false，规则如下:

        boolean 类型并且值是 true, 返回 true
        数值类型并且值不是 0, 返回 true
        字符类型(Char)并且值不是 0, 返回 true
        String 类型并且值不是 "false", "off", "no", 返回 true
        不是 boolean, 数值, 字符, String 的其他类型, 返回 true

        值是 null, 返回 false
```
##遍历
```java
1.普通遍历
        使用 th:each 遍历
<div class="showing">
<h2>遍历</h2>

<table>
<thead>
<tr>
<th>id</th>
<th>产品名称</th>
<th>价格</th>
</tr>
</thead>
<tbody>
<tr th:each="p: ${ps}">
<td th:text="${p.id}"></td>
<td th:text="${p.name}"></td>
<td th:text="${p.price}"></td>
</tr>
</tbody>
</table>
</div>
2.  带状态的遍历
        使用 th:each="p,status: ${ps} 方式遍历就把状态放在 status里面了， 同时还用3元表达式判断奇偶

        th:class="${status.even}?'even':'odd'"


        status里还包含了如下信息：
        index 属性, 0 开始的索引值
        count 属性, 1 开始的索引值
        size 属性, 集合内元素的总量
        current 属性, 当前的迭代对象
        even/odd 属性, boolean 类型的, 用来判断是否是偶数个还是奇数个
        first 属性, boolean 类型, 是否是第一个
        last 属性, boolean 类型, 是否是最后一个

        2.1结合 select
        还是用 th:each,但是放在option元素上，就可以遍历出多个下拉框出来了。
        其中 th:selected 表示被选中的项。
<div class="showing">
<h2>遍历 select </h2>
<select size="3">
<option th:each="p:${ps}" th:value="${p.id}"     th:selected="${p.id==currentProduct.id}"    th:text="${p.name}" ></option>
</select>
</div>
        
        2.2结合 单选框
        单选框也是同样的做法，其中 th:checked用于判断是否选中
3.完整的 test.html
        完整的 test.html
<!DOCTYPE HTML>
<html xmlns:th="http://www.thymeleaf.org">
<head>
<title>hello</title>
<meta http-equiv="Content-Type" content="text/html; charset=UTF-8" />
<link rel="stylesheet" type="text/css" media="all" href="../../webapp/static/css/style.css" th:href="@{/static/css/style.css}"/>
<script type="text/javascript" src="../../webapp/static/js/thymeleaf.js" th:src="@{/static/js/thymeleaf.js}"></script>

<style>
        h2{
                text-decoration: underline;
                font-size:0.9em;
                color:gray;
                }
</style>
</head>
<body>

<div class="showing">
<h2>遍历</h2>

<table>
<thead>
<tr>
<th>id</th>
<th>产品名称</th>
<th>价格</th>
</tr>
</thead>
<tbody>
<tr th:each="p: ${ps}">
<td th:text="${p.id}"></td>
<td th:text="${p.name}"></td>
<td th:text="${p.price}"></td>
</tr>
</tbody>
</table>
</div>

<div class="showing">
<h2>带状态遍历</h2>
<table>
<thead>
<tr>
<th>index</th>
<th>id</th>
<th>产品名称</th>
<th>价格</th>
</tr>
</thead>
<tbody>
<tr th:class="${status.even}?'even':'odd'" th:each="p,status: ${ps}">
<td  th:text="${status.index}"></td>
<td th:text="${p.id}"></td>
<td th:text="${p.name}"></td>
<td th:text="${p.price}"></td>
</tr>
</tbody>
</table>
</div>

<div class="showing">
<h2>遍历 select </h2>

<select size="3">
<option th:each="p:${ps}" th:value="${p.id}"     th:selected="${p.id==currentProduct.id}"    th:text="${p.name}" ></option>
</select>

</div>

<div class="showing">
<h2>遍历 radio </h2>

<input name="product" type="radio" th:each="p:${ps}" th:value="${p.id}"  th:checked="${p.id==currentProduct.id}"     th:text="${p.name}"  />

</div>

<div class="showing">
<h2>条件判断</h2>
<p th:if="${testBoolean}" >如果testBoolean 是 true ，本句话就会显示</p>
<p th:if="${not testBoolean}" >取反 ，所以如果testBoolean 是 true ，本句话就不会显示</p>
<p th:unless="${testBoolean}" >unless 等同于上一句，所以如果testBoolean 是 true ，本句话就不会显示</p>
<p th:text="${testBoolean}?'当testBoolean为真的时候，显示本句话，这是用三相表达式做的':''" ></p>
</div>

<div class="showing">
<h2>显示 转义和非转义的 html 文本</h2>
<p th:text="${htmlContent}" ></p>
<p th:utext="${htmlContent}" ></p>
</div>

<div class="showing">
<h2>显示对象以及对象属性</h2>
<p th:text="${currentProduct}" ></p>
<p th:text="${currentProduct.name}" ></p>
<p th:text="${currentProduct.getName()}" ></p>
</div>

<div class="showing" th:object="${currentProduct}">
<h2>*{}方式显示属性</h2>
<p th:text="*{name}" ></p>
</div>

<div class="showing">
<h2>算数运算</h2>
<p th:text="${currentProduct.price+999}" ></p>
</div>

<div class="showing">
<div th:replace="include::footer1" ></div>
<div th:replace="include::footer2(2015,2018)" ></div>
</div>

</body>

</html>
```
##内置工具
```java
1.test.html
        使用#dates这个内置工具进行格式化日期
        thymeleaf 内置工具
        像 #date 这样的 thymeleaf内置工具有很多种，一共有如下16种。
```
##热更新
```java
1.idea 热更新
        在 idea2017 里， springboot thymeleaf 修改 html 之后不能立即看到效果，要重新启动 Application 才可以看到效果。 这样做开发效率肯定是大受影响的。
        本知识点讲解如何进行相关设置，以达到修改 html 之后，马上就可以看到效果。
2.pom.xml
        首先要确保 pom.xml 里有热部署的依赖和插件：
        做法很简单，在pom.xml中新增加一个依赖和一个插件就行了。
        依赖：

<dependency>
<groupId>org.springframework.boot</groupId>
<artifactId>spring-boot-devtools</artifactId>
<optional>true</optional> <!-- 这个需要为 true 热部署才有效 -->
</dependency>


        插件：

<plugin>
<groupId>org.springframework.boot</groupId>
<artifactId>spring-boot-maven-plugin</artifactId>
</plugin>


        这一点在前面的 热部署 教程里已经有讲解了。
3.idea 设置
        然后是 idea 设置。
        设置两个内容：
        1. 项目自动编译
        2. automake 选项开启
```