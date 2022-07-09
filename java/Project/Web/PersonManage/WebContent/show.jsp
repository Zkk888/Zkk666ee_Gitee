<%@ page language="java" contentType="text/html; charset=UTF-8"
    pageEncoding="UTF-8"%>
<%@ page import="com.util.PageHelper" %>
<%@ taglib uri="http://java.sun.com/jstl/core_rt" prefix="c" %>
<%
	String path=request.getContextPath();
%>
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>主页面</title>
</head>

<script type="text/javascript">
	var pids=document.getElementsByName("pids");
	function checkAll(){
		for(var i=0;i<pids.length;i++){
			pids[i].checked=true;
		}
	}
	
	
	function reverseCheck(){
		for(var i=0;i<pids.length;i++){
			pids[i].checked=false;
		}
	}
	
	function dotoDelAll(){
		//在这里两件事
		//1.先把选中的元素的  id拿到  
		//2.将这些选中的id作为参数 传入到控制器
		var newIds=new Array();
		var j=0;
		for(var i=0;i<pids.length;i++){
			if(pids[i].checked){
				newIds[j]=pids[i].value;
				j++;
			}
		}
		if(newIds.length>0){
			//1,3,5,7
			location.href="/PersonManage/DelPersonByCheckbox?pids="+newIds;
		}
	}
</script>

<body style="text-align: center">
<center>
	<!--   e l表达式       ${ 这里写作用域内的内容的名称  }    比如     ${list}
	${作用域.list}  
	${pageScope.list}表示从page范围找名字叫list的内容  
	${requestScope.list} 表示从request范围
	${sessionScope.list} 表示从session范围
	${applicationScope.list} 表示从app范围
	前边的scope可以不写   不写的话  会依次从四个作用  从小到大的范围去找 
	${personList}
	
	jstl   标准标签函式库（JavaServer Pages Standard Tag Library）   
	taglib uri="http://java.sun.com/jstl/core_rt" prefix="c"
	前缀c表示我们所有的jstl标签都以c开头   因为这是一种规范
	其他的框架也有各自的标签库 
	比如 spring框架  标签开头 通常都是  s  
	   -->
	   <div style="height: 50px">
	   		欢迎你:${pname}
	   		
	   		<form action="<%=path%>/GetAllPersonByPageAndFuzzy" method="post">
	   		请输入名字<input type="text" name="spname">
	   		班级：<select name="spgrade">
	   		<option value="0">班级列表</option>
			<option value="2">java1902</option>
			<option value="3">java1903</option>
			<option value="4">java1904</option>
			<option value="5">java1573</option>
			<input type="submit" value="查询">
			</form>
		</select>
	   </div>
	   
	   <hr/>
	   <table>
	   		<tr>
	   			<td>人员编号</td>
	   			<td>姓名</td>
	   			<td>年龄</td>
	   			<td>生日</td>
	   			<td>密码</td>
	   			<td>班级编号</td>
	   			<td><input type="button" value="全选" onclick="checkAll()"></td>
	   			<td><input type="button" value="反选" onclick="reverseCheck()"></td>
	   			<td><input type="button" onclick="dotoDelAll()" value="批量删除"></td>
	   		</tr>
	   		<c:forEach items="${list}" var="person">
	   			<tr>
	   			<td>${person.pid}</td>
	   			<td>${person.pname}</td>
	   			<td>${person.page}</td>
	   			<td>${person.pbir}</td>
	   			<td>${person.pwd}</td>
	   			<td>${person.grade.gname}</td>
	   			<td><input type="checkbox" name="pids" value="${person.pid}"></td>
	   			<td><a href="<%=path%>/UpdatePersonServlet?pid=${person.pid}">修改</a></td>
	   			<td><a href="<%=path%>/DelPersonByIdServlet?pid=${person.pid}"  onclick="if(confirm('是否确定删除'+'${person.pname}'+'？')==false)return false">删除</a></td>
	   		</tr>
	   		</c:forEach>
	   		<tr>
	   		<%
	   			Object obj=request.getAttribute("ph");
	   			PageHelper ph=(PageHelper)obj;
	   			int pNo=ph.getPageNo();
	   			if(pNo>1){
	   		%>
	   		
	   			<td><a href="<%=path%>/GetAllPersonByPageServlet?pageNo=1">首页</a></td>
	   			<td><a href="<%=path%>/GetAllPersonByPageServlet?pageNo=${ph.pageNo-1}">上一页</a></td>
	   		<%
	   			}
	   			if(pNo<ph.getPageCount()){
	   		%>
	   			<td><a href="<%=path%>/GetAllPersonByPageServlet?pageNo=${ph.pageNo+1}">下一页</a></td>
	   			<td><a href="<%=path%>/GetAllPersonByPageServlet?pageNo=${ph.pageCount}">尾页</a></td>
	   		<%
	   			}
	   		%>
	   		</tr>
	   </table>
	   </center>
</body>

</html>