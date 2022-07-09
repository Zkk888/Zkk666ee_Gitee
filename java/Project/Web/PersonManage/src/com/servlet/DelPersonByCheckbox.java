package com.servlet;

import java.io.IOException;
import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import com.service.PersonService;
import com.service.impl.PersonServiceImpl;

@WebServlet("/DelPersonByCheckbox")
public class DelPersonByCheckbox extends HttpServlet {
	private static final long serialVersionUID = 1L;
       
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		System.out.println(request.getParameter("pids"));	
		String [] pids=request.getParameter("pids").split(",");
		PersonService ps=new PersonServiceImpl();
		int count=0;
		for (int i = 0; i < pids.length; i++) {
			if(!pids[i].equals("")) {
				int pid=Integer.parseInt(pids[i]);
				count+=ps.delPersonById(pid);
			}
		}
		if(count==pids.length) {
			response.sendRedirect("/PersonManage/GetAllPersonServlet");
		}
	}

	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
