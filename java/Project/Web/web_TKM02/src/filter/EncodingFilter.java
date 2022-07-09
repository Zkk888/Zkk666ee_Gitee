package filter;

import javax.servlet.*;
import javax.servlet.annotation.WebFilter;
import java.io.IOException;
import java.nio.charset.StandardCharsets;

/**
 * Filter是一个接口
 * 用于在请求到达控制器之前 和 请求响应到页面之前
 * 做一些 类似于拦截的操作
 * 比如 我们可以通过过滤器设置编码格式
 *
 */

//注解的方式
@WebFilter("/*")
public class EncodingFilter implements Filter {

    @Override
    public void init(FilterConfig filterConfig) throws ServletException {
        System.out.println("过滤器初始化");  //一开tomcat就初始化
    }

    @Override
    public void doFilter(ServletRequest request, ServletResponse response, FilterChain chain) throws IOException, ServletException {
        //处理post请求乱码
        request.setCharacterEncoding("UTF-8");
        //处理响应乱码
        response.setContentType("text/html;charset=utf-8");
        chain.doFilter(request,response);//放行


        //在servlet用
        //String str = "a";
        //new String(str.getBytes("iso-8859-1"),"UTF-8")


    }

    @Override
    public void destroy() {

    }
}
