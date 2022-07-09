<%--
  Created by IntelliJ IDEA.
  User: 醉瑜
  Date: 2021/6/2
  Time: 22:46
  To change this template use File | Settings | File Templates.
--%>
<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<%@ taglib uri="http://java.sun.com/jsp/jstl/core"  prefix="c" %>
<html>
<head>
    <title>Title</title>
</head>
<body >
    <form  action="/UpdateOrAddHeroServlet" method="post">
        <input type="text" name="hid" value="${h.hid}" hidden="hidden"> <!-- readonly="readonly"  -->
        大名：<input type="text" name="hName" value="${h.hName}"><br/>
        生辰：<input type="date" name="hBornDate" value="${h.hBornDate}"><br/>
        事迹：<input type="text" name="hStory" value="${h.hStory}"><br/>
        国家编号：<!--<input type="text" name="countryId" value="${h.countryId}" hidden="hidden">-->
        <!--多表联动-->
        <select name="countryId">
            <option value="1" <c:if test="${h.countryId eq 1}">selected="selected"</c:if>>魏国</option>
            <option value="2" <c:if test="${h.countryId eq 2}">selected="selected"</c:if>>吴国</option>
            <option value="3" <c:if test="${h.countryId == 3}">selected="selected"</c:if>>蜀国</option>
            <option value="4" <c:if test="${h.countryId == 4}">selected="selected"</c:if>>中立</option>
        </select><br/>
        <input type="submit" value="提交">
    </form>
</body>
</html>
