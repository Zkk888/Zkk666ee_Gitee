#基础
###JDBCUtils
工具类，用于MySQL的连接和关闭

```java
import java.io.FileInputStream;
import java.sql.*;
import java.util.Properties;

public class JDBCUtils {

    //获取配置文件的信息
//____________________________________________________________________
    private static String user;
    private static String password;
    private static String url;
    private static String driver;//驱动名

    //在static代码块下优化
    static {
        try {
            //通过Properties对象获取配置文件的信息
            Properties properties = new Properties();
            properties.load(new FileInputStream("src\\mysql.properties"));
            user = properties.getProperty("user");
            password = properties.getProperty("password");
            url = properties.getProperty("url");
            driver = properties.getProperty("driver");
        } catch (IOException e) {
            //将编译异常转换为运行异常
            //可选择捕获该异常，也可默认处理该异常
            throw new RuntimeException(e);
        }
    }

//____________________________________________________________________
    //连接数据库，返回Connection    
    public static Connection getConnection() {
        try {
            //通过DriverManager驱动类获取MySQL链接
            return DriverManager.getConnection(url, user, password);
        } catch (SQLException e) {
            throw new RuntimeException(e);
        }
    }
//____________________________________________________________________
    //关闭相关资源
    //1.ResultSet 结果集
    //2.Statement 或者 PreparedStatement
    //3.Connection
    //如果需要关闭就传入对象，不然就传入null
    public static void close(ResultSet set, Statement statement, Connection connection){
        try {
            //判断是否为null
            if (set != null) {
                set.close();
            }
            if (statement != null) {
                statement.close();
            }
            if (connection != null) {
                connection.close();
            }
        }catch (SQLException e){
            throw new RuntimeException(e);
        }
    }

}
```