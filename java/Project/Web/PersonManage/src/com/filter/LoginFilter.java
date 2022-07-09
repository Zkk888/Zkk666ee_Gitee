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

//括号中填写的值其实就是我们之前配置的  url-pattern
//这个值是一个String数组
public class LoginFilter implements Filter{

	@Override
	public void doFilter(ServletRequest request, ServletResponse response, FilterChain chain) {
		//这个过滤器目前要拦截到达 show.jsp 的页面的请求
		//如果没有登录 就不让请求访问这个页面  而是先去登录
		//如何判断当前这个用户已经登录过了？
		HttpServletRequest req=(HttpServletRequest) request;
		HttpServletResponse res=(HttpServletResponse) response;
		Object obj=req.getSession().getAttribute("pname");
		if(obj!=null) {
			try {
				chain.doFilter(request, response);
			} catch (IOException | ServletException e) {
				e.printStackTrace();
			}
		}else {
			try {
				res.sendRedirect("/PersonManage/login.jsp");
			} catch (IOException e) {
				e.printStackTrace();
			}
		}
	}
	
}
