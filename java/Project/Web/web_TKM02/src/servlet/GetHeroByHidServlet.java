package servlet;

import entity.Hero;
import service.HeroService;
import service.impl.HeroServiceImpl;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebFilter;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;
@WebServlet("/GetHeroByHidServlet")  //注释的方法~
public class GetHeroByHidServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
      int hid = Integer.parseInt(request.getParameter("hid"));  //得到一定是字符串
        System.out.println(hid);
        HeroService heroService = new HeroServiceImpl();
        Hero hero = heroService.getHeroByHid(hid);
        System.out.println(hero.getCountryId());
        request.setAttribute("h",hero);
        //只能用转发一次请求
        request.getRequestDispatcher("/modify.jsp").forward(request,response);
    }
    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        doGet(request,response);
    }
}
