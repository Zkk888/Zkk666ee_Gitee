<%--
  Created by IntelliJ IDEA.
  User: 醉瑜
  Date: 2021/6/2
  Time: 8:23
  To change this template use File | Settings | File Templates.
--%>
<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<html>
<head>
    <title>Title</title>
</head>
<body>
<!--
EL表达式 expression langua
作用：可以用于获取四个作用域的值(从作用域找厉害，不用setAttribute直接获取),
        el表达式中用四个隐式对象指定作用范围
        如果不指定，将以此从小到大的范围查找
        找不到不会报错
书写格式：${对象名.属性名}
隐式对象：（范围从小到大）
        pageScope
        requestScope
        sessionScope
        applicationScope
-->
恭喜你，登录成功，欢迎你~<%=request.getAttribute("uName")%>
${name}
</body>
</html>
