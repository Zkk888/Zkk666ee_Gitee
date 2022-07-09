```html
<%@page contentType="text/html; charset=UTF-8"      ----相当于response.setContentType("text/html; charset=UTF-8"); 通知浏览器以UTF-8进行中文解码
    pageEncoding="UTF-8" import="java.util.*"%>     ----是JSP的<%@page指令
你好 JSP                                             ----import="java.util.*
                                                    ----导入其他类，如果导入多个类，彼此用,逗号隔开，像这样 import="java.util.*,java.sql.*"
<br>
<%=new Date().toLocaleString()%>        ---输出当前时间，相当于在Servlet中使用response.getWriter()进行输出
                                        ---response.getWriter().println(new Date().toLocaleString());

1.为什么JSP可以在html中运行java代码？ 这是因为JSP被转译成了Servlet
```
***
```html
jsp由这些页面元素组成：
1. 静态内容
就是html,css,javascript等内容
2. 指令
以<%@开始 %> 结尾，比如<%@page import="java.util.*"%>
3. 表达式 <%=%>
用于输出一段html
4. Scriptlet
在<%%> 之间，可以写任何java 代码
5. 声明
在<%!%> 之间可以声明字段或者方法。但是不建议这么做。
6. 动作
<jsp:include page="Filename" > 在jsp页面中包含另一个页面。在包含的章节有详细的讲解
7. 注释 <%-- -- %>
不同于 html的注释 <!-- --> 通过jsp的注释，浏览器也看不到相应的代码，相当于在servlet中注释掉了
```
```html
1.<%="hello jsp"%>就相当于<%out.println("hello jsp");%>
            ---<%=%> 不需要分号结尾，<%%> 需要以分号结尾，和java代码一样
2.for:
            <%@ page language="java" contentType="text/html; charset=UTF-8"
            pageEncoding="UTF-8" import="java.util.*"%>
            <%
            List<String> words = new ArrayList<String>();
                words.add("today");
                words.add("is");
                words.add("a");
                words.add("great");
                words.add("day");
                %>
                <table width="200px" align="center" border="1" cellspacing="0">
                    <%for (String word : words) {%>
                    <tr>
                        <td><%=word%></td>
                    </tr>
                    <%}%>
                </table>
3.include(包含)：--版权声明信息
            1.首先准备一个footer.jsp
                        <hr>、
                        <p style="text-align:center">copyright@2016
                        </p>
            2.指令include 
                        <%@include file="footer.jsp" %>
            3.动作include
                        <jsp:include page="footer.jsp" />
    如果是动作include
    <jsp:include page="footer.jsp" />
    footer.jsp的内容不会被插入到 hello.jsp 转译 成的hello_jsp.java中，还会有一个footer_jsp.java独立存在。 
    hello_jsp.java 会在服务端访问footer_jsp.java,然后把返回的结果，嵌入到响应中。
4.传参
    指令<%@include 会导致两个jsp合并成为同一个java文件，所以就不存在传参的问题，在发出hello.jsp 里定义的变量，直接可以在footer.jsp中访问。
    而动作<jsp:include />其实是对footer.jsp进行了一次独立的访问，那么就有传参的需要。
    <hr>
    <p style="text-align:center">copyright@<%=request.getParameter("year")%>
    </p>
    -------------------------------------------------------
    <%@page contentType="text/html; charset=UTF-8"
    pageEncoding="UTF-8" import="java.util.*"%>
    你好 JSP
    <%=new Date().toLocaleString()%>
    <jsp:include page="footer.jsp">
        <jsp:param  name="year" value="2017" />
    </jsp:include>
5.跳转：
        1.客户端跳转
                jsp的客户端跳转和Servlet中是一样的。
                response.sendRedirect("hello.jsp");
        2.服务端跳转
                与Servlet的服务端跳转一样，也可以使用
                request.getRequestDispatcher("hello.jsp").forward(request, response);
                或者使用动作，简化代码
                <jsp:forward page="hello.jsp"/>
6.cookie:
    setCookie.jsp
                在web目录下创建一个文件 setCookie.jsp
                Cookie c = new Cookie("name", "Gareen");
                创建了一个cookie,名字是"name" 值是"Gareen"
                c.setMaxAge(24 * 60 * 60);
                表示这个cookie可以保留一天，如果是0，表示浏览器一关闭就销毁
                c.setPath("/");
                Path表示访问服务器的所有应用都会提交这个cookie到服务端，如果其值是 /a, 那么就表示仅仅访问 /a 路径的时候才会提交 cookie
                response.addCookie(c);
                通过response把这个cookie保存在浏览器端
                访问地址：
                http://127.0.0.1/setCookie.jsp
        <%@ page language="java" contentType="text/html; charset=UTF-8"
        pageEncoding="UTF-8" import="javax.servlet.http.Cookie"%>
        <%
        Cookie c = new Cookie("name", "Gareen");
        c.setMaxAge(60 * 24 * 60);
        c.setPath("/");
        response.addCookie(c);
        %>
        <a href="getCookie.jsp">跳转到获取cookie的页面</a>
    getCookie.jsp
        <%@ page language="java" contentType="text/html; charset=UTF-8"
        pageEncoding="UTF-8" import="javax.servlet.http.Cookie"%>
        <%
        Cookie[] cookies = request.getCookies();
        if (null != cookies)
        for (int d = 0; d <= cookies.length - 1; d++) {
        out.print(cookies[d].getName() + ":" + cookies[d].getValue() + "<br>");
        }
        %>
7.session:
    Session对应的中文翻译是会话。
    会话指的是从用户打开浏览器访问一个网站开始，无论在这个网站中访问了多少页面，点击了多少链接，都属于同一个会话。 
    直到该用户关闭浏览器为止，都属于同一个会话。
        setSession.jsp
                <%@ page language="java" contentType="text/html; charset=UTF-8"
                pageEncoding="UTF-8" import="javax.servlet.http.Cookie"%>
                <%
                session.setAttribute("name", "teemo");
                %>
                <a href="getSession.jsp">跳转到获取session的页面</a>
        getSession.jsp
                <%@ page language="java" contentType="text/html; charset=UTF-8"
                pageEncoding="UTF-8" import="javax.servlet.http.Cookie"%>
                <%
                String name = (String)session.getAttribute("name");
                %>
                session中的name: <%=name%>
        如果浏览器把cookie功能关闭，那么服务端就无法获取jsessionid,每一次访问，都会生成一个新的session对象。
        为了解决这个问题，可以使用
        response.encodeURL("getSession.jsp")
        response.encodeURL方法会把getSession.jsp这个url转换为
        getSession.jsp;jsessionid=22424AEA86ADBE89F335EEB649D997A8
        通过这个方式，提交jsessionid到服务器。 服务器根据这个jsessionid匹配到对应的session. 与session相关的功能，就可以正常工作了。
    session的有效期:
            这个时间，在Tomcat默认配置下，是30分钟。
            可以通过 d:/tomcat/conf/web.xml 中的session-config 配置进行调整
8.作用域（两个网页需要respons传递数据）
    1.pageContext---当前页面
            准备setContext.jsp和getContext.jsp，分别表示向作用域设置数据，和从作用域获取数据。
            pageContext表示当前页面作用域
            通过pageContext.setAttribute(key,value)的数据，只能在当前页面访问，在其他页面就不能访问了。
                ----Attribute-回忆DOM获取属性值的方式
                    setContext.jsp
                        <%@ page language="java" contentType="text/html; charset=UTF-8"
                        pageEncoding="UTF-8"%>
                        <%
                        pageContext.setAttribute("name","gareen");
                        %>
                        <%=pageContext.getAttribute("name")%>
                    getContext.jsp
                        <%@ page language="java" contentType="text/html; charset=UTF-8"
                        pageEncoding="UTF-8"%>
                        <%=pageContext.getAttribute("name")%>
    2.requestContext---一次请求--随着本次请求结束，其中的数据也就被回收。
                    <%request.setAttribute("name","gareen");%>
                    <%=request.getAttribute("name")%>
    3.requestContext与服务端跳转
                <%@ page language="java" contentType="text/html; charset=UTF-8"
                pageEncoding="UTF-8"%>
                <%
                request.setAttribute("name","gareen");
                %>
                <jsp:forward page="getContext.jsp"/>
        requestContext指的是一次请求
        如果发生了服务端跳转，从setContext.jsp跳转到getContext.jsp，--这其实，还是一次请求--。 所以在getContext.jsp中，可以取到在requestContext中设置的值
        这也是一种页面间传递数据的方式
    4.requestContext与客户端跳转
        客户端跳转，浏览器会发生一次新的访问，新的访问会产生一个新的request对象。
        所以页面间客户端跳转的情况下，是无法通过request传递数据的。通过response
                <%@ page language="java" contentType="text/html; charset=UTF-8"
                pageEncoding="UTF-8"%>
                <%
                request.setAttribute("name","gareen");
                response.sendRedirect("getContext.jsp");
                %>
    5.sessionContext---当前会话（多个网页也属于一个会话response）
            sessionContext 指的是会话，从一个用户打开网站的那一刻起，无论访问了多少网页，链接都属于同一个会话，直到浏览器关闭。
            所以页面间传递数据，也是可以通过session传递的。
                不同用户对应的session是不一样的，所以session无法在不同的用户之间共享数据
                        <%
                        session.setAttribute("name","gareen");
                        response.sendRedirect("getContext.jsp");
                        %>
    6.applicationContext
             指的是全局，所有用户共享同一个数据
                <%
                application.setAttribute("name","gareen");
                System.out.println(application == request.getServletContext());
                response.sendRedirect("getContext.jsp");
                %>
```
***
```html
1.隐式对象              request,response,out
                        pageContext, session,application
                        page,config,exception
                page 对象即表示当前对象
                JSP 会被编译为一个Servlet类 ，运行的时候是一个Servlet实例。 page即代表this
                    page:<%=page%>------this:<%=this%>
 config:config可以获取一些在web.xml中初始化的参数。        ---testconfig.jsp-----
        <servlet>                                               <%@ page language="java" contentType="text/html; charset=UTF-8"                              
            <!-- 把 testconfig.jsp配置为一个 servlet -->          pageEncoding="UTF-8" import="java.util.*"%>
            <servlet-name>testconfig</servlet-name>             database-ip: <%=config.getInitParameter("database-ip")%>
            <jsp-file>/testconfig.jsp</jsp-file>
            <!-- 配置初始化参数 -->
            <init-param>
                <param-name>database-ip</param-name>
                <param-value>127.0.0.1</param-value>
            </init-param>
        </servlet>
        <!-- 将路径 testconfig映射到testconfig.jsp -->
        <servlet-mapping>
            <servlet-name>testconfig</servlet-name>
            <url-pattern>/testconfig</url-pattern>
        </servlet-mapping>
 exception
                1. 准备一个try.jsp
                    设置errorPage="catch.jsp"，表示有异常产生的话，就交给catch.jsp处理
                    故意在里面造成数组越界异常
                2. 准备一个catch.jsp
                    设置 isErrorPage="true"，表示当前页面可以使用exception对象
        <%@ page language="java" contentType="text/html; charset=UTF-8"
        pageEncoding="UTF-8" errorPage="catch.jsp"%>
        <%
        int[] a = new int[10];
        a[20] = 5;
        %>
                <%@ page language="java" contentType="text/html; charset=UTF-8"
                pageEncoding="UTF-8" isErrorPage="true"%>
                <%=exception%>
2.JSTL：
            <%@ taglib uri="http://java.sun.com/jsp/jstl/core" prefix="c"%>
            <c:set var="name" value="${'gareen'}" scope="request" />---<%request.setAttribute("name","gareen")%>
            <c:out value="${name}" />---<%=request.getAttribute("name")%>
            <c:remove var="name" scope="request" />---<%request.removeAttribute("name")%>
    if 和 empty:
            <c:set var="hp" value="${10}" scope="request" />
            <c:if test="${hp<5}">
                <p>这个英雄要挂了</p>
            </c:if>
            <%
            pageContext.setAttribute("weapon", null);
            pageContext.setAttribute("lastwords", "");
            pageContext.setAttribute("items", new ArrayList());
            %>
            <c:if test="${empty weapon}">
                <p>没有装备武器</p>
            </c:if>
    choose：
            <c:choose>
                <c:when test="${hp<5}">
                    <p>这个英雄要挂了</p>
                </c:when>
                <c:otherwise>
                    <p>这个英雄觉得自己还可以再抢救抢救</p>
                </c:otherwise>
            </c:choose>
    forEach：
            <c:forEach items="${heros}" var="hero" varStatus="st"  >
                <tr>
                    <td><c:out value="${st.count}" /></td>
                    <td><c:out value="${hero}" /></td>
                </tr>
            </c:forEach>
            </table>
                items="${heros}" 表示遍历的集合
                var="hero" 表示把每一个集合中的元素放在hero上
                varStatus="st" 表示遍历的状态
    forTokens
            <c:set var="heros" value="塔姆,艾克;巴德|雷克赛!卡莉丝塔" />
            <c:forTokens items="${heros}" delims=":;|!" var="hero">
                <c:out value="${hero}" /> <br />
            </c:forTokens>
    fmt:formatNumber 格式化数字
            <%@ taglib uri="http://java.sun.com/jsp/jstl/fmt"  prefix='fmt' %>
            <c:set var="money" value="888.8" />
            <c:set var="pi" value="3.1415926" />
            最少两个小数点:
            <fmt:formatNumber type="number" value="${money}" minFractionDigits="2"/>
            <br>
            最多两个小数点:
            <fmt:formatNumber type="number" value="${pi}" maxFractionDigits="2" />
    fmt:formatDate 格式化日期
            <%@ taglib uri="http://java.sun.com/jsp/jstl/fmt"  prefix='fmt' %>
            <%
            Date now = new Date();
            pageContext.setAttribute("now",now);
            %>
            完整日期: <fmt:formatDate value="${now}" pattern="G yyyy年MM月dd日 E"/><br>
            完整时间: <fmt:formatDate value="${now}" pattern="a HH:mm:ss.S z"/><br>
            常见格式: <fmt:formatDate value="${now}" pattern="yyyy-MM-dd HH:mm:ss"/>
    fn:
            <%@ taglib prefix="fn" uri="http://java.sun.com/jsp/jstl/functions" %>

fn:contains(string, substring)-----如果参数string中包含参数substring，返回true
fn:containsIgnoreCase(string, substring)-----如果参数string中包含参数substring（忽略大小写），返回true
fn:endsWith(string, suffix)-----如果参数 string 以参数suffix结尾，返回true
fn:escapeXml(string)------将有特殊意义的XML (和HTML)转换为对应的XML character entity code，并返回
fn:indexOf(string, substring)-----返回参数substring在参数string中第一次出现的位置
fn:join(array, separator)-----将一个给定的数组array用给定的间隔符separator串在一起，组成一个新的字符串并返回。
fn:length(item)-----返回参数item中包含元素的数量。参数Item类型是数组、collection或者String。如果是String类型,返回值是String中的字符数。
fn:replace(string, before, after)-----返回一个String对象。用参数after字符串替换参数string中所有出现参数before字符串的地方，并返回替换后的结果
fn:split(string, separator)-----返回一个数组，以参数separator 为分割符分割参数string，分割后的每一部分就是数组的一个元素
fn:startsWith(string, prefix)-----如果参数string以参数prefix开头，返回true
fn:substring(string, begin, end)-----返回参数string部分字符串, 从参数begin开始到参数end位置，包括end位置的字符
fn:substringAfter(string, substring)-----返回参数substring在参数string中后面的那一部分字符串
fn:substringBefore(string, substring)-----返回参数substring在参数string中前面的那一部分字符串
fn:toLowerCase(string)-----将参数string所有的字符变为小写，并将其返回
fn:toUpperCase(string)-----将参数string所有的字符变为大写，并将其返回
fn:trim(string)-----去除参数string 首尾的空格，并将其返回
```
***
##EL
```html
1.需要在<%@page 标签里加上isELIgnored="false"
            取值：   
                <c:set var="name" value="${'gareen'}" scope="request" />
                通过标签获取name: <c:out value="${name}" /> <br>
                通过 EL 获取name: ${name}
2.作用域优先级
            EL会按照从高到低的优先级顺序获取
            pageContext>request>session>application
3.JavaBean概念
        JavaBean的标准
            1. 提供无参public的构造方法(默认提供)
            2. 每个属性，都有public的getter和setter
            3. 如果属性是boolean,那么就对应is和setter方法
        获取JavaBean的属性
                像这样 ${hero.name} ，就会自动调用getName方法了
                注： 如果属性是boolean类型，那么就会自动调用isXXX方法了
                        <%
                        Hero hero =new Hero();
                        hero.setName("盖伦");
                        hero.setHp(616);
                        request.setAttribute("hero", hero);
                        %>
                        英雄名字 ： ${hero.name} <br>
                        英雄血量 ： ${hero.hp}
4.结合JSTL的<c:forEach
    
                <table width="200px" align="center" border="1" cellspacing="0">
                    <tr>
                        <td>编号</td>
                        <td>英雄</td>
                    </tr>
                    <c:forEach items="${heros}" var="hero" varStatus="st"  >
                        <tr>
                            <td>${st.count}</td>
                            <td>${hero}</td>
                        </tr>
                    </c:forEach>
                </table>
5.取参        ${param.name}
6.eq:
        eq相等 ne、neq不相等，
        gt大于， lt小于
        gt大于， lt小于
        gte、ge大于等于
        lte、le 小于等于
        not非 mod求模
        is [not] div by是否能被某数整除
        is [not] even是否为偶数
        is [not] odd是否为奇


                <%@ page language="java" contentType="text/html; charset=UTF-8"
                pageEncoding="UTF-8" import="java.util.*"%>
                <%@ <tag></tag>lib uri="http://java.sun.com/jsp/jstl/core" prefix="c"%>
                <%
                request.setAttribute("killNumber", "10");
                %>
                c:if 的用法，运行结果：
                <c:if test="${killNumber>=10}">
                    超神
                </c:if>
                <c:if test="${killNumber<10}">
                    还没超神
                </c:if>
                <br>
                c:choose 的用法，运行结果：
                <c:choose>
                    <c:when test="${killNumber>=10}">
                        超神
                    </c:when>
                    <c:otherwise>
                        还没超神
                    </c:otherwise>
                </c:choose>
                <br>
                EL表达式eq的用法，运行结果：
                ${killNumber ge 10? "超神":"还没超神" }
```
