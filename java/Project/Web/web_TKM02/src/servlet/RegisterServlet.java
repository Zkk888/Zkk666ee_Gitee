package servlet;

import entity.User;
import service.UserService;
import service.impl.UserServiceImpl;

import javax.servlet.ServletException;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;
import java.io.PrintWriter;

public class RegisterServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        //shift + alt + l 快速生成接受变量
        //响应乱码(不仅仅是get) (弹窗)
        //方式一
        // request.setCharacterEncoding("utf-8");
        // response.setHeader("Content-Type","text/html;charset=utf-8");
        //方式二
        response.setContentType("text/html;charset=utf-8");

        //响应乱码(post)
        request.setCharacterEncoding("utf-8");
        UserService userService = new UserServiceImpl();   //接口的好处
        String userName = request.getParameter("userName");
        String password = request.getParameter("pwd");
        User user = new User(userName,password);
        response.setContentType("text/html;charset=utf-8");
        //加弹窗
        PrintWriter out = response.getWriter();
        if(userService.register(user)){
            out.print("<script>alert('恭喜你，注册成功，将跳转到登录页面!') ; location.href='/login.jsp';</script>");
        }
        //先弹窗再跳转
       /*if(userService.register(user)){
            request.getRequestDispatcher("/login.jsp").forward(request,response);
        }*/else {
            request.getRequestDispatcher("/error.jsp").forward(request,response);
        }
    }

    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        doGet(request,response);
    }
}
