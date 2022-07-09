package service;

import entity.User;

/**
 * 本类负责user表的相关业务逻辑
 */
public interface UserService {
    int getUserCount();
    boolean login(String userName,String passWord);
    boolean register(User user);

}
