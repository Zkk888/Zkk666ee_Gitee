<%@ page language="java" contentType="text/html; charset=UTF-8"
    pageEncoding="UTF-8"%>
<%
	String path=request.getContextPath();
%>
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>登录界面</title>
</head>
<script type="text/javascript">
	function gotoReg(){
		location.href="modify.jsp"
	}
</script>
<body>
<%
	Cookie cks[]=request.getCookies();
	if(cks!=null){
		for(Cookie ck:cks){
			if(ck.getName().equals("regName")){
				String rName=ck.getValue();
				request.setAttribute("rName", rName);
			}
		}
	}
	
%>
	<form action="<%=path %>/login" method="post">
		用户名：<input type="text" name="pname"  value="${rName}" >
		密码<input type="password" name="pwd">
		<input type="submit" value="登录"> 
		<input type="button" value="注册" onclick="gotoReg()">
	</form>
</body>
</html>