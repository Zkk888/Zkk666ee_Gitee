##事务
转账(典型业务)
```
//1. Connection对象默认自动提交事务
//2. Connection.setAutoCommit(false) 取消自动提交事务
//3. Connection.commit()
//4. Connection.rollback()                  
```
###转账

```java

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;

public class JDBCUtils_Use {
    public void testDML() {
        //1.得到连接
        Connection connection = null;
        //2.组织sql
        String sql = "UPDATE account SET balance = balance - 100 WHERE id = 1";
        String sql2 = "UPDATE account SET balance = balance + 100 WHERE id = 2";
        //3.创建PreparedStatement对象
        PreparedStatement preparedStatement = null;//扩大作用域，因为要在finally里面关闭
        try {
            connection = JDBCUtils.getConnection(); //connection 默认自动提交事务（银行不给退钱）
            //取消自动提交事务
            //目的就是在catch里捕捉到报错后可以回滚（即让银行退钱）
            connection.setAutoCommit(false); //即会默认开启事务
            PreparedStatement preparedStatement = connection.prepareStatement(sql);
            preparedStatement.executeUpdate();

            int i = 1 / 0;  //制造异常
            preparedStatement = connection.prepareStatement(sql2);
            preparedStatement.executeUpdate();
            
            //如果没异常即符合事务的定义(既转出钱又收到钱)
            connection.commit();
        } catch (SQLException e) {
            //回滚，撤销执行的SQL；
            System.out.println("执行发生异常，撤销执行的SQL");
            try {
                connection.rollback();//默认回滚到事务开始状态
            }catch (SQLException throwables){
                throwables.printStackTrace();
            }
            e.printStackTrace();
        } finally {
            //关闭资源
            JDBCUtils.close(null, preparedStatement, connection);
        }
    }
}
```
***
***
##批处理

```java
//传统方式


import java.sql.Connection;
import java.sql.PreparedStatement;

//1.在mysql.properties配置文件中添加rewriteBatchedStatements=true
public class Batch {
    public void noBatch() throws Exception {
        Connection connection = JDBCUtils.getConnection();
        String sql = "INSERT INTO admin2 VALUES (null,?,?)";
        PreparedStatement preparedStatement = connection.prepareStatement(sql);
        long start = System.currentTimeMillis();//开始时间
        for(int i = 0;i<5000;i++){
            preparedStatement.setString(1,"jack" + i);
            preparedStatement.setString(2,"666");
            preparedStatement.executeUpdate();
        }
        long end = System.currentTimeMillis();//结束时间
        System.out.println("传统的方式耗时= " + (end - start));
        JDBCUtils.close(null,preparedStatement,connection);
    }
    
//批处理方式
    public void batch() throws Exception{
        
        Connection connection = JDBCUtils.getConnection();
        String sql = "INSERT INTO admin2 VALUES (null,?,?)";
        PreparedStatement preparedStatement = connection.prepareStatement(sql);
        long start = System.currentTimeMillis();//开始时间
        for(int i = 0;i<5000;i++){
            preparedStatement.setString(1,"jack" + i);
            preparedStatement.setString(2,"666");
            //将sql语句添加到批处理包中
            preparedStatement.addBatch();
            //当累计到1000条sql语句时再批量执行
            if((i + 1) / 1000 == 0){
                preparedStatement.executeBatch();
                preparedStatement.clearBatch();
            }
        }
        long end = System.currentTimeMillis();//结束时间
        System.out.println("传统的方式耗时= " + (end - start));
        JDBCUtils.close(null,preparedStatement,connection);
    }
}
```