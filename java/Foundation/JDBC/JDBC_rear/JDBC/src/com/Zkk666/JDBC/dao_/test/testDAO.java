package com.Zkk666.JDBC.dao_.test;

import com.Zkk666.JDBC.dao_.dao.jdbc01DAO;
import com.Zkk666.JDBC.dao_.domin.jdbc01;

import java.util.List;

public class testDAO{
    //测试jdbc01DAO 对 jdbc01表的 CRUD 操作
    public void testjdbc01DAO(){
        jdbc01DAO jdbc01dao = new jdbc01DAO();
        //查询返回多行
        List<jdbc01> jdbcs = jdbc01dao.queryMany("SELECT * FROM jdbc01 WHERE ID >= ?",jdbc01.class,1);
        System.out.println("查询结果");
        for(jdbc01 jdbc : jdbcs){
            System.out.println(jdbc);
        }
        //查询返回单行
        jdbc01 jdbc = jdbc01dao.querySingle("SELECT * FROM jdbc01 WHERE id = ?",jdbc01.class,6);
        System.out.println("查询结果");
        System.out.println(jdbc);
        //查询单行单列
        Object query = jdbc01dao.queryScalar("SELECT name FROM jdbc01 WHERE id = ? ",6);
        System.out.println("查询结果");
        System.out.println(jdbc);
        //演示DML操作
        //注意单双引号
        int affectedRow= jdbc01dao.update("INSERT INTO jdbc01 VALUES(null,'张无忌',?,?,?)","男","2002-10-20",9999);
        System.out.println(affectedRow>0 ? "执行成功" : "执行没有影响表");
    }

}
