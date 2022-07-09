package servlet;

import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
import java.io.IOException;
import java.sql.ResultSet;
import java.sql.SQLException;

import utils.BaseDao;

public class LoginServlet extends HttpServlet {

    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
        //shift + alt + l 快速生成接受变量
        //响应乱码(get)
        //方式一
       // request.setCharacterEncoding("utf-8");
       // response.setHeader("Content-Type","text/html;charset=utf-8");
        //方式二
        response.setContentType("text/html;charset=utf-8");

        //响应乱码(post)
        request.setCharacterEncoding("utf-8");

        String userName = request.getParameter("userName");
        String password = request.getParameter("pwd");
        String sql = "select * from user where username = ? and password= ?";
        BaseDao bd = new BaseDao();
        ResultSet rs = bd.getDataByAny(sql, userName, password);
        if (rs != null) {
            try {
                if (rs.next()) {
                    //System.out.println("登录成功");
                    request.setAttribute("uName", userName);
                    request.getRequestDispatcher("/success.jsp").forward(request, response);  //转发，一次请求
                }else {
                    request.getRequestDispatcher("/error.jsp").forward(request,response);
                }
            }catch (SQLException e){
                e.printStackTrace();
            }
        }

    }
    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response) throws ServletException, IOException {
      doGet(request,response);
    }


}
