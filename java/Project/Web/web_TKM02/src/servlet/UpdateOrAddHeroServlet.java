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
import java.text.ParseException;
import java.text.SimpleDateFormat;
import java.util.Date;

@WebServlet("/UpdateOrAddHeroServlet")
public class UpdateOrAddHeroServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {

        /**
         * 目前添加和修改使用同一个控制器(servlet)
         * 如何判断请求是添加还是修改
         * 通过 hid 的值判断，若为空则是添加，不空则是修改
         */


        //日期转换
        SimpleDateFormat sdf = new SimpleDateFormat("yyyy-MM-dd");


        String hName = request.getParameter("hName");
        String hBornDate = request.getParameter("hBornDate");
        String hStory = request.getParameter("hStory");
        int countryId = Integer.parseInt(request.getParameter("countryId"));
        Date date = null;          //局部变量必须先赋值再使用
        try {
            date = sdf.parse(hBornDate);
        } catch (ParseException e) {     //解析异常，输入aaaaa肯定无法解析
            e.printStackTrace();
        }
        HeroService heroService = new HeroServiceImpl();
        String hidStr = request.getParameter("hid");
        System.out.println(hidStr.length());

        int result = 0;

        if(!"".equals(hidStr)) {
            //hid有值属于修改
            int hid = Integer.parseInt(hidStr);   //就是修改那个页面上输入的Id
            Hero hero = new Hero(hid,hName,date,hStory,countryId);

            result = heroService.updateHeroByHid(hero);

        }else {
            //hid为空属于添加
            Hero hero = new Hero(hName,date,hStory,countryId);
            result = heroService.addHero(hero);
        }
        if(result==1){
            response.sendRedirect("/GetAllHeroByPageServlet"); //修改、添加都是正确才提交
        }







    }

    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        doGet(request,response);
    }
}
