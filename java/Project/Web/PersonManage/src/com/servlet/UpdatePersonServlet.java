package com.servlet;

import java.io.IOException;
import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import com.entity.Person;
import com.service.PersonService;
import com.service.impl.PersonServiceImpl;

@WebServlet("/UpdatePersonServlet")
public class UpdatePersonServlet extends HttpServlet {
	private static final long serialVersionUID = 1L;
       
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		String strPid=request.getParameter("pid");
		int pid=0;
		if(strPid!=null) {
			pid=Integer.parseInt(strPid);
		}
		PersonService ps=new PersonServiceImpl();
		Person p=ps.getPersonById(pid);
		request.setAttribute("person", p);
		request.getRequestDispatcher("/modify.jsp").forward(request, response);
		//拿到id以后 先根据当前id查询出来你要修改的内容
		//然后放到一个盒子内
		//然后再调转到一个页面
		//这个页面就是用于信息的页面
		//直接显示当前你已经查找好的人的信息 
		
	}
	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
