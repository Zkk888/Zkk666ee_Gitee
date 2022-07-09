package servlet;

import java.io.IOException;
import java.util.List;

import javax.servlet.ServletException;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import bean.Hero;
import DAO.HeroDAO;

public class HeroListServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        req.setCharacterEncoding("utf-8");
        resp.setCharacterEncoding("utf-8");
        resp.setContentType("text/html;charSet=utf-8");
        List<Hero> heros = new HeroDAO().list();
        StringBuffer sb = new StringBuffer();
        sb.append("<table align=\"center\" border=\"1\" cellpadding=\"1\">");
        sb.append("<tr><td>id</td><td>name</td><td>hp</td><td>damage</td><td>edit</td><td>delete</td></tr>");
        String format ="<tr><td>%d</td><td>%s</td><td>%f</td><td>%d</td><td><a href=\"/editHero?id=%d\">edit</a></td><td><a href=\"/deleteHero?id=%d\">delete</a></td></tr>";
        for(Hero hero: heros){
            String tr = String.format(format, hero.getId(), hero.getName(), hero.getHp(), hero.getDamage(),hero.getId(),hero.getId());
            //format 和后面的参数一一对应
            sb.append(tr);
        }
        sb.append("</table>");

        resp.getWriter().write(sb.toString());
    }

    @Override
    protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {

    }
}