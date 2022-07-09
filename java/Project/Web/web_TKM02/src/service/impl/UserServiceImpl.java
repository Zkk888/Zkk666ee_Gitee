package service.impl;

import DAO.UserDao;
import DAO.impl.UserDaoImpl;
import entity.User;
import service.UserService;

public class UserServiceImpl implements UserService {
    UserDao userDao = new UserDaoImpl();
        @Override
        public int getUserCount() {
            return userDao.getUserCount();
        }

    /**
     *登录和注册本质就是查、增的限定条件
     */
    @Override
    //UserDao层查到的数据的具体使用
    public boolean login(String userName, String passWord) {
        User user = userDao.getUserByUserName(userName);
        if(user!=null){
            if(user.getPassword().equals(passWord)){
                return true;
            }
        }
            return false;
    }

    @Override
    public boolean register(User user) {
        return userDao.addUser(user)==1 ? true : false;
    }


}
