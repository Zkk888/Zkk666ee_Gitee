<%@ page language="java" contentType="text/html; charset=UTF-8"
    pageEncoding="UTF-8"%>
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>Insert title here</title>
</head>
<body>
	<form action="<%=request.getContextPath()%>/uploadFile" enctype="multipart/form-data" method="post">
		<input type="file" name="imgname">
		<input type="submit" value="提交">
	</form>
	
	<img src="http://localhost:8081/img/76646c67-7ed2-4256-81e6-286f4238d9c1a.jpg">
</body>
</html>