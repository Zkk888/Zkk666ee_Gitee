package com.filter;

import java.io.IOException;

import javax.servlet.Filter;
import javax.servlet.FilterChain;
import javax.servlet.ServletException;
import javax.servlet.ServletRequest;
import javax.servlet.ServletResponse;
import javax.servlet.annotation.WebFilter;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
//@WebFilter(urlPatterns="/*")
public class NewLoginFilter implements Filter{

	@Override
	public void doFilter(ServletRequest request, ServletResponse response, FilterChain chain)
			throws IOException, ServletException {
		//目前这个过滤器仍然是拦截没有登录的请求的 
		//也就是我们需要先将请求的路径获取到 
		//然后进行分析  
		//除了两种情况不拦截
		//1.去login.jsp这种请求
		//2.去/login  这个控制器的请求 
		
		//URI  表示统一资源标识符   https://www.baidu.com
		//URL  表示统一资源定位符   /PersonManage/     show.jsp
		
		//比如我们当前项目中的uri   
		//  /PersonManage/    DelPersonByIdServlet   
		// /PersonManage/     DoUpdateOrAddPersonServlet
		// /PersonManage/     GetAllPersonServlet
		//整个路径称之为  URI   后边的部分叫URL
		//URL是URI的子集   是URI的一部分   URI包含 URL
		HttpServletRequest req=(HttpServletRequest) request;
		HttpServletResponse res=(HttpServletResponse) response;
		String url= req.getRequestURI();
		if(url.contains("login.jsp") 
				|| url.contains("login")
				|| url.contains("modify") 
				|| url.contains("CheckNameWithAjax")
				|| url.contains("DoUpdateOrAddPersonServlet")
				|| url.contains("save")
				|| url.contains("SessionAndCookie")
				){
			chain.doFilter(req, res);
		}else {
			if(req.getSession().getAttribute("pname")==null) {
				res.sendRedirect("/PersonManage/login.jsp");
			}else {
				chain.doFilter(request, response);
			}
		}
	}

}
