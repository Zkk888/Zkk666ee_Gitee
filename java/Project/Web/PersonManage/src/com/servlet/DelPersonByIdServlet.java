package com.servlet;

import java.io.IOException;
import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import com.service.PersonService;
import com.service.impl.PersonServiceImpl;

@WebServlet("/DelPersonByIdServlet")
public class DelPersonByIdServlet extends HttpServlet {
	private static final long serialVersionUID = 1L;
       
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		String strPid=request.getParameter("pid");
		int pid=0;
		if(strPid!=null) {
			pid=Integer.parseInt(strPid);
		}
		PersonService ps=new PersonServiceImpl();
		if(ps.delPersonById(pid)==1) {
//			request.getRequestDispatcher("/show.jsp").forward(request, response);
			response.sendRedirect("/PersonManage/GetAllPersonServlet");
		}else {
			request.getRequestDispatcher("/error.jsp").forward(request, response);
		}
	}

	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
