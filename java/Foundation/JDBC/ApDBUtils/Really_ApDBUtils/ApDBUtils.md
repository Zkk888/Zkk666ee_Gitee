DBUtils类中有
```java
1.QueryRunner类: 封装了SQL的执行, 线程安全, 实现增删改查,批处理
2.ResultSetHandler接口: 处理java.sql.ResultSet  将数据按要求转换为另一种形式
3.queryRunner.query   queryRunner.update 以及分别传入的参数和用什么类型的值接收



1.多行:List<jdbc01> list = queryRunner.query(connection, sql, new BeanListHandler<>(jdbc.class), 1);
  单行:jdbc01 jdbc = queryRunner.query(connection,sql,new BeanHandler<>(jdbc01.class),4);
  单行单列:Object query = queryRunner.query(connection,sql,new ScalarHandler(),4);
2.DML update:int affectedRow = queryRunner.update(connection,sql,"张阿生",4);
      insert:int affectedRow = queryRunner.update(connection,sql,'林青霞','女','1966-10-12','122');
      delete:int affectedRow = queryRunner.update(connection,sql,'5');
```

```java
import java.sql.Connection;
import java.sql.SQLException;
import java.util.List;

public class DBUtils_Use {
    //Apache_DBUtils + druid 完成对jdbc01 的CRUD

    //___________________________________________________
    //返回结果是多行//返回结果是多行//返回结果是多行//返回结果是多行
    //___________________________________________________

    public void testMany() throws SQLException {  //返回结果是多行
        //得到连接(druid)
        Connection connection = JDBCUtilsByDruid.getConnection();
        //使用DBUtils类和接口，先导入DBUtils.jar 再add……
        //创建 QueryRunner
        QueryRunner queryRunner = new QueryRunner();
        //执行相关方法，返回ArrayList集
        String sql = "SELECT * FROM jdbc01 WHERE id >= ?";
        //query 方法就是执行SQL，得到resultset 再将其封装到ArrayList中 (！一步到位！ )
        //connection:连接（properties）
        //new BeanListHandler<>(jdbc.class): 将resultset转换为jdbc01对象再封装到ArrayList中
        //___________________________________________________________________________
        //底层运用反射机制去获取jdbc01类的属性(类名定义的和表名相同!)(属性：id、name……)
        //___________________________________________________________________________
        // 1就是为SQL占位符 ? 赋值
        List<jdbc01> list = queryRunner.query(connection, sql, new BeanListHandler<>(jdbc01.class), 1);
        System.out.println("输出集合的信息");
        for (jdbc01 jdbc : list) {  //用jdbc01类
            System.out.println(jdbc);
        }

        //释放资源
        //底层得到的resultment,会再query方法中关闭，并且关闭preparedstatement(看源码)
        JDBCUtilsByDruid.close(null, null, connection);
    }
    
    
    

    //___________________________________________________
    //返回结果是单行
    //___________________________________________________
    public void testSingle() throws SQLException{
        //得到连接(druid)
        Connection connection = JDBCUtilsByDruid.getConnection();
        //使用DBUtils类和接口，先导入DBUtils.jar 再add……
        //创建 QueryRunner
        QueryRunner queryRunner = new QueryRunner();
        //执行相关方法，返回ArrayList集
        String sql = "SELECT * FROM jdbc01 WHERE id = ?";
        jdbc01 jdbc = queryRunner.query(connection,sql,new BeanHandler<>(jdbc01.class),4);
        JDBCUtilsByDruid.close(null,null,connection);
    }


    //___________________________________________________
    //返回结果是单行单列（一个Object对象）
    //___________________________________________________
    public void testSingeSinge(){
        //得到连接(druid)
        Connection connection = JDBCUtilsByDruid.getConnection();
        //使用DBUtils类和接口，先导入DBUtils.jar 再add……
        //创建 QueryRunner
        QueryRunner queryRunner = new QueryRunner();
        String sql = "select name from jdbc01 where id = ?";
        
        //单行单列用的是ScalarHandler()
        Object query = queryRunner.query(connection,sql,new ScalarHandler(),4);
        JDBCUtilsByDruid.close(null,null,connection);
    }



    //___________________________________________________
    //DML操作
    //___________________________________________________
    public void testDML(){
        //得到连接(druid)
        Connection connection = JDBCUtilsByDruid.getConnection();
        //使用DBUtils类和接口，先导入DBUtils.jar 再add……
        //创建 QueryRunner
        QueryRunner queryRunner = new QueryRunner();
        String sql = "update jdbc01 set name = ? where id = ?";
        int affectedRow = queryRunner.update(connection,sql,"张阿生",4);
        //affectedRow 受影响的函数
        System.out.println(affectedRow > 0 ? "执行成功":"执行没有影响到表");
        JDBCUtilsByDruid.close(null,null,connection);
    }

    public void testDML2(){
        //得到连接(druid)
        Connection connection = JDBCUtilsByDruid.getConnection();
        //使用DBUtils类和接口，先导入DBUtils.jar 再add……
        //创建 QueryRunner
        QueryRunner queryRunner = new QueryRunner();
        String sql = "insert into jdbc01 values(null,?,?,?,?)";  //注意SQL语句中字符串用单引号！！！！！！！！！！！
        int affectedRow = queryRunner.update(connection,sql,'林青霞','女','1966-10-12','122');
        //affectedRow 受影响的函数
        System.out.println(affectedRow > 0 ? "执行成功":"执行没有影响到表");
        JDBCUtilsByDruid.close(null,null,connection);
    }

    public void testDML2(){
        //得到连接(druid)
        Connection connection = JDBCUtilsByDruid.getConnection();
        //使用DBUtils类和接口，先导入DBUtils.jar 再add……
        //创建 QueryRunner
        QueryRunner queryRunner = new QueryRunner();
        String sql = "delete from jdbc01 where id = ?";  //注意SQL语句中字符串用单引号！！！！！！！！！！！
        int affectedRow = queryRunner.update(connection,sql,'5');
        //affectedRow 受影响的函数
        System.out.println(affectedRow > 0 ? "执行成功":"执行没有影响到表");
        JDBCUtilsByDruid.close(null,null,connection);
    }
}
```

