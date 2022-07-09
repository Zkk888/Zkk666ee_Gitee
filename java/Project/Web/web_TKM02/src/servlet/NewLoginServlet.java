package servlet;

import entity.User;
import service.UserService;
import service.impl.UserServiceImpl;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;

@WebServlet("/NewLoginServlet")
public class NewLoginServlet extends HttpServlet {



    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        response.setContentType("text/html;charset=utf-8");
        request.setCharacterEncoding("utf-8");


        String userName = request.getParameter("userName");
        String password = request.getParameter("pwd");
        System.out.println(userName + password);
        UserServiceImpl us = new UserServiceImpl();
        if(us.login(userName,password)){
            //在页面中显示用户名
            //方式一、 存放在request作用域中可以转发，但是不能保证执行多次其他请求以后依然能够正常显示用户名
           /*
            request.setAttribute("uName",userName);//就是post要携带的一些数据
            request.getRequestDispatcher("/GetAllHero").forward(request,response);
            */
            //方式二、存放在session作用域中，只要浏览器不关闭都显示
            request.getSession().setAttribute("uName",userName);
            response.sendRedirect("/GetAllHeroByPageServlet");//重定向

        }else {
            request.getRequestDispatcher("/error.jsp").forward(request,response);
        }


    }
    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        doGet(request,response);
    }
}
