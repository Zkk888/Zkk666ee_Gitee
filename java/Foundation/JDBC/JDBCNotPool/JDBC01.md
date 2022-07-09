##JDBC
###连接数据库
###admin是管理员表
#入门
```mysql
create table admin (
    name varchar(32) not null unique,
    pwd varchar(32) not null default '')
    character set utf8;
```
***
```bash
public class jdbc01{
  public static void main(String[] args){
    //前提
    将mysql.jar拷贝到项目下的libs文件中(自行创建),并add到项目中
    //1.注册驱动
    //2.得到连接
    //3.执行sql
    //4.关闭连接资源
    
    public void connect04() throws ClassNotFoundException,SQLException{ 
  
    //使用反射加载了 Driver 类
    Class.forName("com.mysql.jdbc.Driver");
    
    //创建 url user password
    String url = "jdbc:mysql://localhost:3306/jdbc01";
    String user = "root";
    String password = "zjr";
    
    Connection connection = DriverManager.getConncetion(url,user,password);
    System.out.println("第四种方式" + connection);
        }
  }
}
```
```bash
public void connect05() throws IOException,ClassNotFoundException{
  //通过Properties对象获取配置文件的信息
  Properties properties = new Properties();
  properties.load(new FileInputStream("src\\配置文件名"));
  //获取相关值
  String user = properties.getProperty("user");
  String password = properties.getProperty("password");
  String driver = properties.getProperty("driver");
  String url = properties.getProperty("url");
  
  Class.forName("com.mysql.jdbc.Driver");
  Connection connection = DriverManager.getConncetion(url,user,password);
  System.out.println("第五种方式" + connection);
  }
```
***

```java
import java.sql.Date;
import java.sql.Statement;

public class ResultSet {
    public static void main(Strig[] args) {
        //通过Properties对象获取配置文件的信息
        Properties properties = new Properties();
        properties.load(new FileInputStream("src\\配置文件名"));
        //获取相关值
        String user = properties.getProperty("user");
        String password = properties.getProperty("password");
        String driver = properties.getProperty("driver");
        String url = properties.getProperty("url");
        Class.forName("com.mysql.jdbc.Driver");
        Connection connection = DriverManager.getConncetion(url, user, password);

        Statement statement = connection.createStation();
        String sql = "select id , name , sex , borndate from actor";
        //执行给定的SQL语句，返回单个ResultSet对象
        ResultSet resultSet = statement.executeQuery(sql);

        //resultSet指向表头（列属性），使用while 取出数据
        while (resultSet.next()) {  //光标向后移动，如果没有更多行返回false
            //resultSet相当于指向对象的指针(单个对象就是每一行)
            int id = resultSet.getInt(1);
            String name = resultSet.getString(2);
            String sex = resultSet.getString(3);
            Date date = resultSet.getDate(4);
            System.out.println(id + "\t" + name + "\t" + sex + "\t" + date);
            

        }

        resultSet.close();
        statement.close();
        connection.close();

    }
}
```
_____________________________________________________________________
_____________________________________________________________________
_____________________________________________________________________
###PreparedStatement
    
```java
import java.sql.Date;
import java.sql.PreparedStatement;
import java.sql.Statement;
import java.util.Scanner;

public class ResultSet {
    public static void main(Strig[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.println("请输入管理员的名字：");
        String admin_name = scanner.nextLine();
        System.out.println("请输入管理员的密码：");
        String admin_pwd = scanner.nextLine();


        //通过Properties对象获取配置文件的信息
        Properties properties = new Properties();
        properties.load(new FileInputStream("src\\配置文件名"));
        //获取相关值
        String user = properties.getProperty("user");
        String password = properties.getProperty("password");
        String driver = properties.getProperty("driver");
        String url = properties.getProperty("url");
        Class.forName("com.mysql.jdbc.Driver");
        Connection connection = DriverManager.getConncetion(url, user, password);

        //得到PreparedStatement
        //sql语句的？相当于占位符
        String sql = "select name , pwd from admin where name = ? and pwd = ?";
        //PreparedStatement的独特方法(preparedstatement是实现了PreparedStatement接口的实现类的对象)
        PreparedStatement preparedStatement = connection.prepareStatement(sql);
        
        //给？赋值(sql语句的参数索引从1开始)
        preparedStatement.setString(1,admin_name);
        preparedStatement.setString(2,admin_pwd);
        
        
        //执行给定的SQL语句，返回单个ResultSet对象
        //()里没有sql，PreparedStatement的独特方法已经关联sql
        //select用的是executeQuerry()
        ResultSet resultSet = preparedStatement.executeQuery();

        //resultSet指向表头（列属性），使用while 取出数据
        while (resultSet.next()) {  //光标向后移动，如果没有更多行返回false
            //resultSet相当于指向对象的指针(单个对象就是每一行)
            int id = resultSet.getInt(1);
            String name = resultSet.getString(2);
            String sex = resultSet.getString(3);
            Date date = resultSet.getDate(4);
            System.out.println(id + "\t" + name + "\t" + sex + "\t" + date);


        }

        resultSet.close();
        statement.close();
        connection.close();

    }
}
```
****
```java
import java.sql.Date;
import java.sql.PreparedStatement;
import java.sql.Statement;
import java.util.Scanner;

public class ResultSet {
    public static void main(Strig[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.println("请输入管理员的名字：");
        String admin_name = scanner.nextLine();
        System.out.println("请输入管理员的密码：");
        String admin_pwd = scanner.nextLine();


        //通过Properties对象获取配置文件的信息
        Properties properties = new Properties();
        properties.load(new FileInputStream("src\\配置文件名"));
        //获取相关值
        String user = properties.getProperty("user");
        String password = properties.getProperty("password");
        String driver = properties.getProperty("driver");
        String url = properties.getProperty("url");
        Class.forName("com.mysql.jdbc.Driver");
        Connection connection = DriverManager.getConncetion(url, user, password);

        //得到PreparedStatement
        //sql语句的？相当于占位符
//_____________________________________________________________________________________________
        //String sql = "select name , pwd from admin where name = ? and pwd = ?";
        //前提有一个admin表
        String sql = "insert into admin values(?,?)";
//_____________________________________________________________________________________________        
        //PreparedStatement的独特方法(preparedstatement是实现了PreparedStatement接口的实现类的对象)
        PreparedStatement preparedStatement = connection.prepareStatement(sql);

        //给？赋值(sql语句的参数索引从1开始)
        preparedStatement.setString(1, admin_name);
        preparedStatement.setString(2, admin_pwd);


        //执行给定的SQL语句，返回单个ResultSet对象
        //()里没有sql，PreparedStatement的独特方法已经关联sql
    //_________________________________________________________________________    
        //select用的是executeQuerry()
        //ResultSet resultSet = preparedStatement.executeQuery();
        int rows = preparedStatement.executeUpdate();
        System.out.println(rows > 0 ? "执行成功" : "执行失败");
        //_________________________________________________________________________     
        //resultSet指向表头（列属性），使用while 取出数据
      /*  while (resultSet.next()) {  //光标向后移动，如果没有更多行返回false
            //resultSet相当于指向对象的指针(单个对象就是每一行)
            int id = resultSet.getInt(1);
            String name = resultSet.getString(2);
            String sex = resultSet.getString(3);
            Date date = resultSet.getDate(4);
            System.out.println(id + "\t" + name + "\t" + sex + "\t" + date);


        }
       */
       //  resultSet.close();
        preparedStatement.close();
        connection.close();

    }
}
```
增删改是executeUpdate()
查是executeQuerry()
```bash
//剩下的update和delete
        String sql = "delete from admin where name = ?"
        preparedStatement.setString(1, admin_name);
____________________________________________________________________
        String sql = "update admin set pwd = ? where name = ?"
        preparedStatement.setString(1, admin_pwd);
        preparedStatement.setString(2, admin_name);

```
##jdbc API小结
```bash
1.DriverManager(驱动管理类): getConnection(url,user,pwd)//获取到链接
2.Connection接口: preparedStatement(sql)//生成预处理对象
3.Statement接口: executeUpdate(sql) //执行DML语句, 返回影响的行数
                 executeQuery(sql) //执行查询, 返回ResultSet对象
                 execute(sql) //执行任意的sql, 返回布尔值
4.PreparedStatement接口: executeUpdate(sql) //执行DML语句, 返回影响的行数
                        executeQuery(sql) //执行查询, 返回ResultSet对象
                        execute(sql) //执行任意的sql, 返回布尔值
                        setXxx(占位符索引(从1开始), 要给的占位符值)
5.ResultSet结果集 .next()//向下移动一行, 没有下一行返回false
                 .previous()向上移动一行
                 .getXxx(列名"id")         //返回对应列的值, 接受类型为Xxx(String)
                 .getObject(列名||列索引(从1开始))   //返回对应列的值, 接受类型为Object
               
```
****
