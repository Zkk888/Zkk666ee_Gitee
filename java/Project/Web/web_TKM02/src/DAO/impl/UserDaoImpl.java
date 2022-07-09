package DAO.impl;

import DAO.UserDao;
import entity.User;
import utils.BaseDao;

import java.sql.ResultSet;
import java.sql.SQLException;

/**
 * 一个类同时需要继承父类和实现接口
 * 先继承，后实现
 */
public class UserDaoImpl extends BaseDao implements UserDao {
    @Override
    public int getUserCount() {
        String sql="select count(1) from user";
        ResultSet  rs = this.getDataByAny(sql);
        int count=0;
        try{
            if(rs.next()){
                count = rs.getInt(1);
            }
        }catch (SQLException e){
            e.printStackTrace();
        }
        return count;
    }

    @Override
    /**
     * 登录和注册等多个方法都可以用，所以写在DAO层
     */
    public User getUserByUserName(String userName) {
        String sql="select * from user where username=?";
        ResultSet rs = this.getDataByAny(sql,userName);
        User user = null;
        try{
            while (rs.next()){
                user = new User();
                user.setuId(rs.getInt(1)); //根据列号获取
                //rs.getInt("uid")  根据列名获取
                user.setUserName(rs.getString("username"));
                user.setPassword(rs.getString("password"));
            }
        }catch (SQLException e){
            e.printStackTrace();
        }
        return user;
    }

    @Override
    public int addUser(User user) {
        String sql = "insert into user(username,password) values(?,?)";
        this.modifyDataByAny(sql,user.getUserName(),user.getPassword());
        return 1;
    }

}
