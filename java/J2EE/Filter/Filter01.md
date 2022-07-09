```java
首先第一次访问的页面是login.html，当输入了用户名和密码，并点击登录按钮后，就进行了一次请求，进入到过滤器中。
此时，过滤器AuthFilter中的if (uri.endsWith("login.html") || uri.endsWith("login"))生效，执行了代码块chain.doFilter(request, response);，意味着过滤器放行了，可以继续执行。
接着在LoginServlet.java中获取login.html中的用户名和密码，并进行比较，比较正确后，执行以下代码
request.getSession().setAttribute("userName", name);
            response.sendRedirect("listHero");
意思是：第一句在session中保存用户名；第二句是重定向到listHero。
此时重定向到listHero有发生了第二次请求，第二次进入到过滤器中，执行判断。
if (uri.endsWith("login.html") || uri.endsWith("login"))不满足，跳过。
然后if (null == userName)判断用户名是否为空，如果是空，则重定向到login.html；如果非空，过滤器放行，继续执行listHero后续的代码（显示Hero列表）。

当用户再次访问时，session中已经存有用户名了，if (null == userName)就不会执行，过滤器会放行。
```
```java
1.编写 FirstFilter
        package filter;

import java.io.IOException;
import java.text.SimpleDateFormat;
import java.util.Date;

import javax.servlet.Filter;
import javax.servlet.FilterChain;
import javax.servlet.FilterConfig;
import javax.servlet.ServletException;
import javax.servlet.ServletRequest;
import javax.servlet.ServletResponse;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

public class FirstFilter implements Filter {

    @Override
    public void destroy() {

    }

    @Override
    public void doFilter(ServletRequest req, ServletResponse res, FilterChain chain)
            throws IOException, ServletException {
        HttpServletRequest request = (HttpServletRequest) req;
        HttpServletResponse response = (HttpServletResponse) res;

        String ip = request.getRemoteAddr();
        String url = request.getRequestURL().toString();
        SimpleDateFormat sdf = new SimpleDateFormat("yyyy-MM-dd HH:mm:ss");
        Date d = new Date();
        String date = sdf.format(d);

        System.out.printf("%s %s 访问了 %s%n", date, ip, url);
        chain.doFilter(request, response);
    }

    @Override
    public void init(FilterConfig arg0) throws ServletException {

    }

}


2.配置web.xml
<url-pattern>/ *</url-pattern>--------------表示所有的访问都会过滤
          //注意/*
<url-pattern>*.jsp</url-pattern>-------------就表示只过滤jsp

<filter>
    <filter-name>FirstFilter</filter-name>
    <filter-class>filter.FirstFilter</filter-class>
</filter>
 
<filter-mapping>
    <filter-name>FirstFilter</filter-name>
    <url-pattern>/ *</url-pattern>
                //注意/*
</filter-mapping>

3.与Servlet需要配置自启动才会随着tomcat的启动而执行init()方法不一样。设置……等于True
Filter一定会随着tomcat的启动自启动。
        
        
package filter;
 
import java.io.IOException;
import java.text.SimpleDateFormat;
import java.util.Date;
 
import javax.servlet.Filter;
import javax.servlet.FilterChain;
import javax.servlet.FilterConfig;
import javax.servlet.ServletException;
import javax.servlet.ServletRequest;
import javax.servlet.ServletResponse;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;
 
public class FirstFilter implements Filter {
 
    @Override
    public void destroy() {
 
    }
 
    @Override
    public void doFilter(ServletRequest req, ServletResponse res, FilterChain chain)
            throws IOException, ServletException {
        HttpServletRequest request = (HttpServletRequest) req;
        HttpServletResponse response = (HttpServletResponse) res;
 
        String ip = request.getRemoteAddr();
        String url = request.getRequestURL().toString();
        SimpleDateFormat sdf = new SimpleDateFormat("yyyy-MM-dd HH:mm:ss");
        Date d = new Date();
        String date = sdf.format(d);
 
        System.out.printf("%s %s 访问了 %s%n", date, ip, url);
        chain.doFilter(request, response);
    }
 -------------------------------------------------------------------------
    @Override
    public void init(FilterConfig arg0) throws ServletException {
        System.out.println("First Filter init()");
    }
 
}

4.Filter启动失败
@Override
public void init(FilterConfig arg0) throws ServletException {
        System.out.println("故意造成一个异常");
        Object o = null;
        o.toString();   
        }
```
##中文处理
```java
正确获取UTF-8编码的中文，但是如果有很多servlet都需要获取中文，那么就必须在每个Servlet中增加这段代码。
有一个简便的办法，那就是通过Filter过滤器进行中文处理 ，那么所有的Servlet都不需要单独处理了。

        doFilter方法的第一个参数req,是ServletRequest 类型的，不支持setCharacterEncoding，所以要先强制转换为HttpServletRequest
        package filter;

import java.io.IOException;
import java.text.SimpleDateFormat;
import java.util.Date;

import javax.servlet.Filter;
import javax.servlet.FilterChain;
import javax.servlet.FilterConfig;
import javax.servlet.ServletException;
import javax.servlet.ServletRequest;
import javax.servlet.ServletResponse;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

public class EncodingFilter implements Filter {

    @Override
    public void destroy() {

    }

    @Override
    public void doFilter(ServletRequest req, ServletResponse res, FilterChain chain)
            throws IOException, ServletException {
-----------------------------------------------------------------------
        HttpServletRequest request = (HttpServletRequest) req;
        HttpServletResponse response = (HttpServletResponse) res;

        request.setCharacterEncoding("UTF-8");
-----------------------------------------------------------------------
        chain.doFilter(request, response);
    }

    @Override
    public void init(FilterConfig arg0) throws ServletException {

    }

}

2.配置web.xml
<filter>
<filter-name>EncodingFilter</filter-name>
<filter-class>filter.EncodingFilter</filter-class>
</filter>

<filter-mapping>
<filter-name>EncodingFilter</filter-name>
<url-pattern>/ *</url-pattern>  //拦截过滤所有的访问
</filter-mapping>

3.测试
        package servlet;

        import java.io.IOException;

        import javax.servlet.ServletException;
        import javax.servlet.http.HttpServlet;
        import javax.servlet.http.HttpServletRequest;
        import javax.servlet.http.HttpServletResponse;

        import bean.Hero;
        import dao.HeroDAO;

public class HeroAddServlet extends HttpServlet {

    protected void service(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {
--------------------------------------------------------------
        // request.setCharacterEncoding("UTF-8");  又加了一个EncodingFilter
--------------------------------------------------------------
        Hero hero = new Hero();
        hero.setName(request.getParameter("name"));
        hero.setHp(Float.parseFloat(request.getParameter("hp")));
        hero.setDamage(Integer.parseInt(request.getParameter("damage")));

        new HeroDAO().add(hero);

        response.sendRedirect("/listHero");

    }
}
```