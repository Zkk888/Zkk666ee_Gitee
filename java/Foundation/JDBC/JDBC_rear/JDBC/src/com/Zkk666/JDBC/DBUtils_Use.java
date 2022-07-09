package com.Zkk666.JDBC;

import org.apache.commons.dbutils.QueryRunner;
import org.apache.commons.dbutils.handlers.BeanListHandler;

import java.sql.Connection;
import java.sql.SQLException;
import java.util.List;

public class DBUtils_Use {
    //Apache_DBUtils + druid 完成对jdbc01 的CRUD
    public void test() throws SQLException {  //返回结果是多行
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
        //底层运用反射机制去获取jdbc01类的属性(类名定义的和表名相同!)(属性：id、name……)
        //1就是为SQL占位符 ? 赋值
        List<jdbc01> list = queryRunner.query(connection, sql, new BeanListHandler<>(jdbc01.class), 1);
        System.out.println("输出集合的信息");
        for(jdbc01 jdbc : list){
            System.out.println(jdbc);
        }

        //释放资源
        //底层得到的resultment,会再query方法中关闭，并且关闭preparedstatement(看源码)
        JDBCUtilsByDruid.close(null,null,connection);
    }
}
