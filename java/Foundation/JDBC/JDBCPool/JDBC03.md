##连接池
传统JDBC数据库连接使用DriverManager来获取<br/>
每次向数据库建立连接都要将Connection加载到内存中<br/>
再验证IP地址、用户名和密码。<br/>
每次连接后都得断开，若未断开，容易使数据库内存泄露<br/>

###数据库连接池
预先在缓冲池中放入一定数量的连接<br/>
Java程序需要与数据库建立连接时，就从中取出一个,用完再放回去<br/>
连接可以复用<br/>
如果连接都在使用中，java程序就在等待队列等待

###C3P0

```java
//1.下载C3P0.jar包

import com.mchange.v2.c3p0.ComboPooledDataSource;

import java.sql.Connection;
import java.sql.DriverManager;

public class C3P0_ {
    //方法1：在程序中指定相关参数  url、passw、user
    public void C3P0_01() throws Exception {
        //1.创建数据源对象(管理连接)
        ComboPooledDataSource comboPooledDataSource = new ComboPooledDataSource();
        //通过Properties对象获取配置文件的信息
        Properties properties = new Properties();
        properties.load(new FileInputStream("src\\mysql.properties"));
        user = properties.getProperty("user");
        password = properties.getProperty("password");
        url = properties.getProperty("url");
        driver = properties.getProperty("driver");
        //给数据源相关参数
        comboPooledDataSource.setDriverClass(driver);
        comboPooledDataSource.setJdbcUrl(url);
        comboPooledDataSource.setUser(user);
        comboPooledDataSource.setPassword(password);
        //设置初始化连接数
        comboPooledDataSource.setInitialPoolSize(10);
        //设置最大连接数
        comboPooledDataSource.setMaxPoolSize(50);
        Connection connection = comboPooledDataSource.getConnection();
        System.out.println("连接OK");
        connection.close();
    }
    
    
    //方法2  使用配置文件模板
    //将C3P0文件中c3p0.config.xml 拷贝到 src 目录下
    //该文件指定了连接数据库和连接池的相关参数
    public void C3P0_02(){
        ComboPooledDataSource comboPooledDataSource = new ComboPooledDataSource("zjr");//连接池的名称
        Connection connection = comboPooledDataSource.getConnection();
    }
}
```
***
###德鲁伊连接池

```java
import javax.sql.DataSource;
import java.io.FileInputStream;
import java.sql.Connection;
import java.util.Properties;

public class Druid_ {
    public void Druid() {
        //加入Druid.jar包
        //加入配置文件druid.properties,拷贝到src目录并add as libary
        //创建Properties对象读取配置文件(没有连接池时是mysql.properties)
        Properties properties = new Properties();
        properties.load(new FileInputStream("src\\druid.properties"));
        //创建指定参数连接池
        DataSource dataSource = DruidDataSourceFactory.createDataSource(properties);
        Connection connection = dataSource.getConnection();
        System.out.println("连接成功！");
        connection.close();
    }
}
```
***
