<%--
  Created by IntelliJ IDEA.
  User: 醉瑜
  Date: 2021/6/2
  Time: 16:38
  To change this template use File | Settings | File Templates.
--%>
<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<html>
<head>
    <title>用户注册</title>
    <script type="text/javascript">
        function checkPwd(){
            <!--判断 pwd 与 repwd 是否一致，一致 submmit-->
        }
    </script>
</head>
<body>
<form action="/register" method="post">
    <!-- onsubmit="return checkPwd()" -->
    请输入用户名：<input type="text" name="userName">
    请输入密码：<input type="password" name="pwd" id="pwd">
   <!-- 请再次输入密码：<input type="password" name="pwd" id="repwd">  -->
    <input type="submit" value="注册" >
</form>
</body>
</html>
