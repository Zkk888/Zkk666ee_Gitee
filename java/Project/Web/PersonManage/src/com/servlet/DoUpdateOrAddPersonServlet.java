package com.servlet;

import java.io.IOException;
import java.sql.Date;
import java.text.ParseException;
import java.text.SimpleDateFormat;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.Cookie;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import com.entity.Person;
import com.service.PersonService;
import com.service.impl.PersonServiceImpl;

@WebServlet("/DoUpdateOrAddPersonServlet")
public class DoUpdateOrAddPersonServlet extends HttpServlet {
	private static final long serialVersionUID = 1L;
       
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		String strPid=request.getParameter("pid");
		String pname=request.getParameter("pname");
		int page=Integer.parseInt(request.getParameter("page"));
		String strBir=request.getParameter("pbir");
		SimpleDateFormat sdf=new SimpleDateFormat("yyyy-MM-dd");
		Date pbir=null;
		try {
			pbir = new Date(sdf.parse(strBir).getTime());
		} catch (ParseException e) {
			e.printStackTrace();
		}  
		int gradeid=Integer.parseInt(request.getParameter("gradeid"));
		String pwd=request.getParameter("pwd");
		
		//当前的控制器是用于实现两个操作 一个是添加 一个修改数据
		//添加数据 注册  是没有pid这个参数的值的 
		//而修改的必须要有  pid这个值的 所以我们可以以此属性的值是否为空 来判断 具体是什么操作
		//还可以查看当前的请求是从什么路径来的 
		PersonService ps=new PersonServiceImpl();
		if(strPid!=null && !(strPid.equals(""))) {
			int pid=Integer.parseInt(strPid);
			if(ps.updatePersonById(new Person(pid, pname, page, pbir, pwd, gradeid))==1) {
				response.sendRedirect("/PersonManage/GetAllPersonServlet");
			}
		}else {
			if(ps.addPerson(new Person(pname, page, pbir, pwd, gradeid))==1) {
				Cookie ck=new Cookie("regName", pname);
				response.addCookie(ck);//表示将cookie添加到浏览器中 但是没有持续存活时间
				//也就是说 关闭浏览器 这个cookie就消失  死了  不存在  无  
				//ck.setMaxAge(60*60*24);持续时间 一天  
				response.getWriter().print("注册成功，3秒以后跳转到登录界面…………");
				response.setHeader("refresh", "3,url='/PersonManage/login.jsp'");
//				response.sendRedirect("/PersonManage/GetAllPersonServlet");
			}
		}
	}
	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
