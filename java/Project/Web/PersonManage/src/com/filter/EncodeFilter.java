package com.filter;

import java.io.IOException;

import javax.servlet.Filter;
import javax.servlet.FilterChain;
import javax.servlet.FilterConfig;
import javax.servlet.ServletException;
import javax.servlet.ServletRequest;
import javax.servlet.ServletResponse;
import javax.servlet.annotation.WebFilter;

@WebFilter(urlPatterns="/*")
public class EncodeFilter implements Filter{

	@Override
	public void init(FilterConfig filterConfig) throws ServletException {
		System.out.println("过滤器初始化----------------------------------------");
	}
	
	@Override
	public void doFilter(ServletRequest request, ServletResponse response, FilterChain chain)
			throws IOException, ServletException {
		request.setCharacterEncoding("utf-8");//post请求乱码
		response.setCharacterEncoding("utf-8");//返回数据乱码
		response.setContentType("text/html;charset=utf-8");//解析数据乱码
		chain.doFilter(request, response);
	}
	
	@Override
	public void destroy() {
		System.out.println("过滤器销毁----------------------------------------------");
	}
	
	
	
	//乱码的情况
	//1.post请求乱码   request.set    utf-8
	//2.get请求   tomcat  server.xml 文件 配置 URIEncoding=utf-8
	//3.sql语句乱码  在连接数据库的url后+   useUnicode=true&characterEncoding=utf-8
	//4.返回的数据是乱码 response.setCharacterEncoding("utf-8");
	//5.在页面解析的时候出现了乱码  response.setContentType("text/html;charset=utf-8");
	
	//过滤器   
	
}
