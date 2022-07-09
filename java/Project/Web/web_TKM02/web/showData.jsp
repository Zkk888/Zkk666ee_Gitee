<%@ page import="java.util.List" %>
<%@ page import="entity.Data" %><%--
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
    <title>交通</title>
</head>
<script type="text/javascript">

    var checkData = document.getElementsByName("checkData");

    function checkAll(){
        var allCheck = document.getElementById("checkAll");
        for(var i = 0; i < checkData.length ; i++){
            if(allCheck.checked ==true){   //如果为选中状态，则数组中的全都遍历设置为选中状态
                checkData[i].checked = true;
            }else {
                checkData[i].checked = false;
            }
        }
    }
    function delData(){
        var ids = new Array();
        var j = 0;
        for(var i = 0;i<checkData.length;i++){
            if(checkData[i].checked == true){
              //  alert(checkHero[i].value);
                ids[j] = checkData[i].value;
                j++;
            }
        }

        if(ids.length > 0){
            //跳转到删除的控制器
            //alert("即将跳转到控制器")
            if(confirm("是否确定所选内容")==true) {
                location.href = "/DelDataByCheckBoxSevlet?ids=" + ids;
            }
        }else {
            alert("请选择要删除的内容")
        }
    }
</script>
<body>



<div style="text-align: center">
    <hr >
        欢迎您：${uName}
        <a href="register.jsp">注册</a>
    <hr/>
    <a href="modify.jsp">添加数据</a>
</div>

    <table  border="1" style="margin: auto;" width='60%' >
        <tr align="center">
            <br/>
            <td><input type="checkBox" id="checkAll" onclick="checkAll()"></td>  <!--根据id获取单个值，根据name获取数组-->
            <td>编号</td>
            <td>时间</td>
            <td>经度</td>
            <td>纬度</td>
            <td>
                <input  type="button" value="批量删除"onclick="delData()">
            </td>

        </tr>
        <c:forEach items="${dataList}" var="data">    <!-- hero 是 Hero 对象-->
        <tr align="center">
            <td><input type="checkBox" name="checkData" value="${data.id}"></td>
            <td>${data.id}</td>
            <td>${data.date}</td>
            <td>${data.longitude}</td>
            <td>${data.latitude}</td>
            <!--路径注意-->
            <td><a href="/DelDataByIdServlet?id=${data.id}" onclick="if (confirm('是否确定删除'+'${data.id}' +'？')==false) return false">删除</a></td>
            <td><a href="/GetDataByIdServlet?id=${data.id}">修改</a></td>  <!--修改一定是先查询-->
        </tr>
        <!--大括号省略-->
        </c:forEach>
    </table><br/>
<div style="text-align: center">
    <tr>
        <td>一共${dataCount}条数据，共${pageCount}页，当前第${pageNo}页</td><br/>  <!-- JSTL取数据的好处，不用getAttribute -->
    </tr>

    <!--当前页码大于1的情况下才显示首页和上一页-->
    <c:if test="${pageNo > 1}">
        <br/>
    <a href="/GetAllDataByPageServlet?pageNo=1">首页</a> <!--传入了一个pageNo(但是login后直接进入GetAllHeroByPageServlet,第一次传不进去) -->
    <a href="/GetAllDataByPageServlet?pageNo=${pageNo - 1}">上一页</a>
    </c:if>
    <c:if test="${pageNo < pageCount}">
    <a href="/GetAllDataByPageServlet?pageNo=${pageNo + 1}">下一页</a>
    <a href="/GetAllDataByPageServlet?pageNo=${pageCount}">尾页</a>
    </c:if>
</div>
</body>
</html>
