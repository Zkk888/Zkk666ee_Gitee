<%@ page import="java.util.List" %>
<%@ page import="entity.Hero" %><%--
  Created by IntelliJ IDEA.
  User: 醉瑜
  Date: 2021/6/2
  Time: 18:28
  To change this template use File | Settings | File Templates.
--%>
<%@ page contentType="text/html;charset=UTF-8" language="java" %>
<%@taglib uri="http://java.sun.com/jsp/jstl/core" prefix="c" %>
<html>
<head>
    <title>展示英雄</title>
</head>
<script type="text/javascript">

    var checkHero = document.getElementsByName("checkHero");

    function checkAll(){
        var allCheck = document.getElementById("checkAll");
        for(var i = 0; i < checkHero.length ; i++){
            if(allCheck.checked ==true){   //如果为选中状态，则数组中的全都遍历设置为选中状态
                checkHero[i].checked = true;
            }else {
                checkHero[i].checked = false;
            }
        }
    }
    function delHero(){
        var hids = new Array();
        var j = 0;
        for(var i = 0;i<checkHero.length;i++){
            if(checkHero[i].checked == true){
              //  alert(checkHero[i].value);
                hids[j] = checkHero[i].value;
                j++;
            }
        }

        if(hids.length > 0){
            //跳转到删除的控制器
            //alert("即将跳转到控制器")
            if(confirm("是否确定所选内容")==true) {
                location.href = "/DelHeroByCheckBoxSevlet?hids=" + hids;
            }
        }else {
            alert("请选择要删除的内容")
        }
    }
</script>
<body>



    <%
        /*
        Object obj = request.getAttribute("heroList");
        List<Hero> list = (List<Hero>) obj;
        for(Hero hero : list){
            out.print(hero.getHid() + hero.gethName() + hero.gethBornDate() + hero.gethStory() + hero.getCountryId());
        }
        */
    %>

<!--上面实在是不好看-->
<!--
    JSTL java server pages standard tag library
    作用：用于减少在JSP页面中java 代码的编写，转换为标签的形式来实现数据的渲染、显示
-->
    <hr  >
        欢迎您：${uName}
    <hr/>
    <hr >
        请输入查找名称：<input type="text">
    <select name="countryId">
        <option>请选择</option>
        <option >魏国</option>
        <option >吴国</option>
        <option >蜀国</option>
        <option >中立</option>
    </select>
        <input type="button" value="查询">
        <input type="button" value="批量删除"onclick="delHero()">
    <a href="modify.jsp">添加英雄</a>            <!--这里没有hid的值-->

    <hr/>

    <table  border="1" style="margin: auto;" width='60%' >
        <tr align="center">
            <td><input type="checkBox" id="checkAll" onclick="checkAll()"></td>  <!--根据id获取单个值，根据name获取数组-->
            <td>编号</td>
            <td>大名</td>
            <td>生辰</td>
            <td>事迹</td>
            <td>国家</td>
            <td>国家编号</td>
        </tr>
        <c:forEach items="${heroList}" var="hero">    <!-- hero 是 Hero 对象-->
        <tr align="center">
            <td><input type="checkBox" name="checkHero" value="${hero.hid}"></td>
            <td>${hero.hid}</td>
            <td>${hero.hName}</td>
            <td>${hero.hBornDate}</td>
            <td>${hero.hStory}</td>
            <!--country是hero的内嵌对象 -->
            <td>${hero.country.cName}</td>     <!--依次分析出get方法的名字-->
            <td>${hero.countryId}</td>
            <td><a href="/GetHeroByHidServlet?hid=${hero.hid}">修改</a></td>  <!--修改一定是先查询-->
            <!--路径注意-->
            <td><a href="/DelHeroByHidServlet?hid=${hero.hid}" onclick="if (confirm('是否确定删除'+'${hero.hName}' +'？')==false) return false">删除</a></td>
        </tr>                                                                                                         <!--大括号省略-->
        </c:forEach>
    </table>
    <tr>
        <td>一共${dataCount}条数据，共${pageCount}页，当前第${pageNo}页</td><br/>  <!-- JSTL取数据的好处，不用getAttribute -->
    </tr>
    <!--当前页码大于1的情况下才显示首页和上一页-->
    <c:if test="${pageNo > 1}">
    <a href="/GetAllHeroByPageServlet?pageNo=1">首页</a> <!--传入了一个pageNo(但是login后直接进入GetAllHeroByPageServlet,第一次传不进去) -->
    <a href="/GetAllHeroByPageServlet?pageNo=${pageNo - 1}">上一页</a>
    </c:if>
    <c:if test="${pageNo < pageCount}">
    <a href="/GetAllHeroByPageServlet?pageNo=${pageNo + 1}">下一页</a>
    <a href="/GetAllHeroByPageServlet?pageNo=${pageCount}">尾页</a>
    </c:if>
</body>
</html>
