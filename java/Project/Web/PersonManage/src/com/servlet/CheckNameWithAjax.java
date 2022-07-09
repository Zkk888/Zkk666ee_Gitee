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

@WebServlet(urlPatterns="/CheckNameWithAjax")
public class CheckNameWithAjax extends HttpServlet {
	private static final long serialVersionUID = 1L;
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		String pname=request.getParameter("pname");
		Person person=new Person();
		person.setPname(pname);
		PersonService ps=new PersonServiceImpl();
		boolean flag=ps.getPersonByName(person);
		if(flag) {
			response.getWriter().print("true");
		}else {
			response.getWriter().print(false);
		}
	}

	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
