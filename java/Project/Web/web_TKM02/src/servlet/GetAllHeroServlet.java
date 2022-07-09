package servlet;

import entity.Hero;
import service.HeroService;
import service.impl.HeroServiceImpl;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;
import java.util.List;
@WebServlet("/GetAllHeroServlet")
@Deprecated
public class GetAllHeroServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
       response.setContentType("text/html;charset=utf-8");
       request.setCharacterEncoding("utf-8");
        HeroService heroService = new HeroServiceImpl();

        //旧的  List<Hero> list = heroService.getAllHero();

        List<Hero> list = heroService.getAllHeroAndCountry();
        request.setAttribute("heroList",list);
        request.getRequestDispatcher("/showHero.jsp").forward(request,response);
    }

    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        doGet(request,response);
    }
}
