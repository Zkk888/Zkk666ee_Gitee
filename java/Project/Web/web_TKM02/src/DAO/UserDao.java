package DAO;

import java.util.List;
import entity.User;

/**
 *1.当书写一个功能时，必须先从dao层写
 * 2.dao层的抽象方法
 *      a.分析当前功能属于增删改查哪一种
 *      b.分析根据条件,dao层尽量简化条件 参数
 *      c.思考方法返回什么
 */
public interface UserDao {
    //这个对象只负责当前User表的增删改查
    //接口抽象方法命名格式：动作+目标对象+根据条件
    //getUserByNameAndPassword()
    int getUserCount();
    User getUserByUserName(String userName);

    //要给当前web项目加功能直接从这层开写
    int addUser(User user);

}
