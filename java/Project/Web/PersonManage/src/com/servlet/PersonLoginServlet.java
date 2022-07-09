package com.servlet;

import java.io.IOException;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import com.service.PersonService;
import com.service.impl.PersonServiceImpl;

@WebServlet("/login")
//Servlet中loadOnStartup这个属性表示在服务器启动的时候加载当前控制器
//这个值是int类型的  数值越小 优先级越高
//比如我们在服务器启动的时候 可以读取一些配置文件
public class PersonLoginServlet extends HttpServlet{

	private static final long serialVersionUID = 1L;
	
	
	@Override
	public void init() throws ServletException {
		System.out.println("login控制器初始化了------------------------");
	}
	
	
	
	@Override
	protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
		doPost(req, resp);
	}
	
	
	@Override
	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		//在tomcat中 添加的  URIEncoding只能处理get请求的乱码
		//useUnicode=true&characterEncoding=utf-8  处理sql语句的乱码   
		String pname=request.getParameter("pname");
		String pwd=request.getParameter("pwd");
		PersonService ps=new PersonServiceImpl(); 
		if(ps.login(pname, pwd)) {
//			request.getSession().setAttribute("pname", pname);
//			request.getRequestDispatcher("/success.jsp").forward(request, response);
			request.getSession().setAttribute("pname", pname);
			response.sendRedirect("/PersonManage/GetAllPersonByPageAndFuzzy");
		}else {
			request.getRequestDispatcher("/error.jsp").forward(request, response);
		}
	}
	
	
}
