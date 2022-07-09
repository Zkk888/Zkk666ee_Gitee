package com.servlet;

import java.io.IOException;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.Cookie;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
@WebServlet("/SessionAndCookie")
public class CookieAndSession extends HttpServlet{
		
	
	private static final long serialVersionUID = 1L;
	Cookie cookie=null;
	@Override
	protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
		doPost(req, resp);
	}
	
	@Override
	protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
		//session和cookie不得不说的秘密
		//session失效时间 30分钟   秒为单位  存储在服务器端  当浏览器关闭 这个session就找不到了 
		//cookie失效时间 默认就是关浏览器就失效  存储在客户端 也就是本机电脑 
		//session 没有最大上限的  键值对的形式存储数据的 
		//cookie最大是  4kb   4096  字节  byte  
		//session  主要作用是用来干啥的？session就相当于打电话  用于  保持通话  的一个唯一标识   
		System.out.println(req.getSession().getId()); 
		req.getSession().setAttribute("userName", "张三");
		//我们的session其实是基于cookie来存在的   也就是说我们可以将cookie增加时间
		//从而使当前的session一致保持通话  
		//session 存放在cookie中  JSESSIONID=“……………………”
		
//		54ACD044930916B34727C26B52C2399C
//		FF25B56F93DFC3AC94CDD5955BCC12D3
		Cookie [] cks=req.getCookies();
		if(cookie==null) {
			if(cks!=null) {
				for (int i = 0; i < cks.length; i++) {
					if(cks[i].getName().equals("JSESSIONID")) {
						cookie=cks[i];
					}
				}
			}
		}
		
//		Cookie: JSESSIONID=2E3A058F58918F3605F25C0732DAF127
//
		cookie.setMaxAge(300);
		resp.addCookie(cookie);
		resp.sendRedirect("/PersonManage/showname.jsp");
	}
}
