package servlet;

import entity.Hero;
import service.HeroService;
import service.impl.HeroServiceImpl;
import utils.PageUtil;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;
import java.util.List;

@WebServlet("/GetAllHeroByPageServlet")
public class GetAllHeroByPageServlet extends HttpServlet {
    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
       response.setContentType("text/html;charset=utf-8");
       request.setCharacterEncoding("utf-8");

        HeroService heroService = new HeroServiceImpl();
        String pageNoStr = request.getParameter("pageNo");

        if(pageNoStr == null){
            pageNoStr = "1";  //第一次传不过来，自己设置1
        }

        int pageNo = Integer.parseInt(pageNoStr);
        int pageSize = 2;
        int dataCount = heroService.getHeroCount();


        PageUtil pageUtil = new PageUtil();
        pageUtil.setDataCount(dataCount);
        pageUtil.setPageNo(pageNo);
        pageUtil.setPageSize(pageSize);
        int pageCount = pageUtil.getPageCount();  //pageCount 是工具类用传入其他的3个参数算出来的
        //    int pageNo = 1;

        request.setAttribute("pageCount",pageCount);
        request.setAttribute("pageNo",pageNo);
        request.setAttribute("dataCount",dataCount);
        List<Hero> list = heroService.getAllHeroByPage(pageNo,pageSize);
        request.setAttribute("heroList",list);
        request.getRequestDispatcher("/showHero.jsp").forward(request,response);
    }

    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        doGet(request,response);
    }
}
