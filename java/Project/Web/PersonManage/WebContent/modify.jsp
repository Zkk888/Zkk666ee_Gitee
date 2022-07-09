<%@ page language="java" contentType="text/html; charset=UTF-8"
    pageEncoding="UTF-8"%>
    <%	String path=request.getContextPath();  %>
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>Insert title here</title>
</head>
<script type="text/javascript" src="<%=path%>/js/jquery.js"></script>
<script type="text/javascript">
	function checkName(){
		//codeMix 
		var pname=document.getElementById("pname").value;
		var span=document.getElementById("sname");
		if(pname==null || pname==""){
			span.innerHTML="用户名不能为空";
			span.style.color="red";
			return false;
		}else{
			//此时表示你已经输入了内容 那么我们要做的操作就是 去数据库查询一下 查看是否可以注册
			var xhr=new XMLHttpRequest();
			//open方法用于开启一个请求 需要三个参数
			//第二个请求路径，
			//第一个请求的方式  get  post 
			//第三个 请求的类型   布尔类型的 是否是 异步  true
			var url="/PersonManage/CheckNameWithAjax?pname="+pname;
			xhr.open("get",url,true);
			xhr.send();
			xhr.onreadystatechange=function(){
				//readyState  请求的状态编号  0-4  
				//0表示请求初始化
				//1表示去请求连接中
				//2请求处理中
				//3表示请求响应中
				//4请求响应并且处理完成
				//status   404 500  200ok  
				if(xhr.readyState==4 && xhr.status==200){
					var resText=xhr.responseText;
					if(resText=="true"){
						//认为可用的
						span.innerHTML="√";
						span.style.color="green";
						return true;
					}else{
						//认为不可用
						span.innerHTML="用户名已经存在";
						span.style.color="red";
						return false;
					}
					//Jquery实现ajax   非常的简介 方便  好用
				}
			}
		}
	}
	//Jquery  是一个前端框架  使用jquery实现ajax
	function checkNameByJQuery(){
		var pname=$("#pname").val();//等价于   document.getElementById("pname").value;
		var span=$("#sname");
		if(pname==null || pname==""){
			span.css("color","yellow").html("用户名不能为空");
		}else{
			$.ajax({
				//这里实现ajax  实现一个ajax需要哪些东西？
				//url 参数   请求 
				url:"/PersonManage/CheckNameWithAjax",
				data:{"pname":pname},
				type:"get",
				//回调函数   当请求返回的时候所调用的函数 
				success:function(result){
					if(result=="true"){
						span.css("color","green").html("√");
					}else{
						span.css("color","red").html("用户名已经存在");
					}
				}
			});
		}
	}
	
	
	function checkNameByJQueryGet(){
		var pname=$("#pname").val();//等价于   document.getElementById("pname").value;
		var span=$("#sname");
		if(pname==null || pname==""){
			span.css("color","yellow").html("用户名不能为空");
		}else{
			$.get("/PersonManage/CheckNameWithAjax?pname="+pname,function(result){
				if(result=="true"){
					span.css("color","green").html("√");
				}else{
					span.css("color","red").html("用户名已经存在");
				}
			});
		}
	}
	
	function checkNameByJQueryPost(){
		var pname=$("#pname").val();//等价于   document.getElementById("pname").value;
		var span=$("#sname");
		if(pname==null || pname==""){
			span.css("color","yellow").html("用户名不能为空");
		}else{
			$.post("/PersonManage/CheckNameWithAjax",{"pname":pname},function(result){
				if(result=="true"){
					span.css("color","green").html("√");
				}else{
					span.css("color","red").html("用户名已经存在");
				}
			});
		}
	}
</script>
<body>
	<form action="<%=path%>/DoUpdateOrAddPersonServlet"  onsubmit="return checkName()">
		<input type="hidden" name="pid"  value="${person.pid}"><br/>
		用户名：<input type="text" id="pname" name="pname" value="${person.pname}" onblur="checkNameByJQueryPost()" ><span id="sname"></span><br/>
		年龄：<input type="text" name="page" value="${person.page}"><br/>
		生日：<input type="date" name="pbir"><br/>
		密码：<input type="text" name="pwd" value="${person.pwd}"><br/>
		班级：<select name="gradeid">
			<option value="2">java1902</option>
			<option value="3">java1903</option>
			<option value="4">java1904</option>
			<option value="5">java1573</option>
		</select><br/>
		<input type="submit" value="确定">
		<input type="reset" value="重置">
		<input type="button" value="返回" onclick="history.back()">
	</form>
</body>
</html>