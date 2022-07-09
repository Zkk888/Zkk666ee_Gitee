/*
package servlet;

import javax.servlet.ServletException;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;

import DAO.HeroDAO;
import bean.Hero;
//显示默认值的作用（所在的那个响应面）
public class HeroEditServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        req.setCharacterEncoding("utf-8");
        resp.setCharacterEncoding("utf-8");
        resp.setContentType("text/html;charSet=utf-8");
        Hero hero = new HeroDAO().get(Integer.parseInt(req.getParameter("id")));
        StringBuffer sb = new StringBuffer();
        sb.append("<form action=\"updateHero\" method=\"post\">");
        -----------------------------------------------
        sb.append(" <input type=\"hidden\" value=\"%d\">");    没写name!!
        ----------------------------------------------------------罪魁祸首！！！
        sb.append("名字 ： <input type=\"text\" name=\"name\" value=\"%s\"> <br>");
        sb.append("血量 ： <input type=\"text\" name=\"hp\" value=\"%f\"> <br>");
        sb.append("伤害： <input type=\"text\" name=\"damage\" value=\"%d\"> <br>");
        sb.append("ID：<input type=\"text\" name=\"id\" value=\"%d\"><br>");------所以这句不能少
        // 一个大小写id找了2小时呵呵
        sb.append("<input type=\"submit\" value=\"修改英雄\">");
        sb.append("</form>");
       String format = String.format(sb.toString(), hero.getId(),hero.getName(),hero.getHp(),hero.getDamage(),hero.getId());
       resp.getWriter().write(format);
    }

    @Override
    protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
    }
}
*/
package servlet;

import java.io.IOException;

import javax.servlet.ServletException;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import bean.Hero;
import DAO.HeroDAO;

public class HeroEditServlet extends HttpServlet {

    protected void service(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {

        int id = Integer.parseInt(request.getParameter("id"));

        Hero hero = new HeroDAO().get(id);

        StringBuffer format = new StringBuffer();
        response.setContentType("text/html; charset=UTF-8");

        format.append("<!DOCTYPE html>");

        format.append("<form action='updateHero' method='post'>");
        format.append("名字 ： <input type='text' name='name' value='%s' > <br>");
        format.append("血量 ： <input type='text' name='hp'  value='%f' > <br>");
        format.append("伤害： <input type='text' name='damage'  value='%d' > <br>");
        format.append("<input type='hidden' name='id' value='%d'>");
        format.append("<input type='submit' value='更新'>");
        format.append("</form>");

        String html = String.format(format.toString(), hero.getName(), hero.getHp(), hero.getDamage(), hero.getId());

        response.getWriter().write(html);

    }
}