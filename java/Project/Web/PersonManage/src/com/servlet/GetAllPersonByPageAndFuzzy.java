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

@WebServlet("/GetAllPersonByPageAndFuzzy")
public class GetAllPersonByPageAndFuzzy extends HttpServlet {
	private static final long serialVersionUID = 1L;
	
	
	protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		
		
		PageHelper ph=new PageHelper();
		PersonService ps=new PersonServiceImpl();
		String strPageNo=request.getParameter("pageNo");
		if(strPageNo==null) {
			strPageNo="1";
		}
		
		ph.setPageNo(Integer.parseInt(strPageNo));
		ph.setPageSize(2);
		ph.setDataCount(ps.getPersonCount());
		ph.setPageCount(ph.getPageCount());
		
		StringBuffer sb=new StringBuffer();
		String spName=request.getParameter("spname");
		if(spName!=null && !spName.equals("")) {
			sb.append(" and pname like '%"+spName+"%'");
		}
		String gid=request.getParameter("spgrade");
		if(gid!=null && !gid.equals("0")) {
			int pGid=Integer.parseInt(gid); 
			sb.append(" and gradeid="+pGid);
		}
		
		List<Person> list=ps.getPersonByPageAndFuzzy(ph.getPageNo(), ph.getPageSize(), sb);
		request.setAttribute("list",list);
		request.setAttribute("ph", ph);
		request.getRequestDispatcher("/show.jsp").forward(request, response);
	}

	protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
		doGet(request, response);
	}

}
