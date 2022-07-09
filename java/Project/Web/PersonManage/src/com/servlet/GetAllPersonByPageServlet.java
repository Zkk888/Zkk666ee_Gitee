package com.servlet;

import java.io.IOException;
import java.util.List;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import com.entity.Person;
import com.service.PersonService;
import com.service.impl.PersonServiceImpl;
import com.util.PageHelper;

@WebServlet("/GetAllPersonByPageServlet")
public class GetAllPersonByPageServlet extends HttpServlet {
	private static final long serialVersionUID = 1L;
       
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		//我们第一次访问数据的时候是不是就已经实现分页
		
		System.out.println("接收到了请求————————————————————————————");
		String strPageNo=request.getParameter("pageNo");
		if(strPageNo==null) {
			strPageNo="1";
		}
		PageHelper ph=new PageHelper();
		PersonService ps=new PersonServiceImpl();
		ph.setPageNo(Integer.parseInt(strPageNo)); 
		ph.setPageSize(2);
		ph.setDataCount(ps.getPersonCount());
		int pageCount=ph.getPageCount();
		ph.setPageCount(pageCount);
		List<Person> list=ps.getPersonByPage(ph.getPageNo(), ph.getPageSize());
		request.setAttribute("list", list);
		request.setAttribute("ph", ph);
		request.getRequestDispatcher("/show.jsp").forward(request, response);
	}

	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
