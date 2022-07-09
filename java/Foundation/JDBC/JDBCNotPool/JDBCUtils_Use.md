```java
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import JDBCUtils

public class JDBCUtils_Use {
    public void testDML() {
        //1.得到连接
        Connection connection = null;
        //2.组织sql
        String sql = "UPDATE actor SET name = ? WHERE id = ?";
        //3.创建PreparedStatement对象
        PreparedStatement preparedStatement = null;//扩大作用域，因为要在finally里面关闭
        try {
            connection = JDBCUtils.getConnection();
            preparedStatement = connection.prepareStatement(sql);
            //给占位符赋值
            preparedStatement.setString(1, "周星驰");
            preparedStatement.setInt(2, 4);
            //执行
            preparedStatement.executeUpdate();
        } catch (SQLException e) {
            e.printStackTrace();
        } finally {
            //关闭资源
            JDBCUtils.close(null, preparedStatement, connection);
        }
    }

//_______________________________________________________________________
    //Select用的是executeQuerry() 用ResultSet结果集对象接受
    public void testSelect() {
        //1.得到连接
        Connection connection = null;
        //2.组织sql
        String sql = "SELECT * FROM actor";
        //3.创建PreparedStatement对象
        PreparedStatement preparedStatement = null;//扩大作用域，因为要在finally里面关闭
        ResultSet set = null;
        try {
            connection = JDBCUtils.getConnection();
            PreparedStatement preparedStatement = connection.prepareStatement(sql);
            //执行,得到一个结果集
            set = preparedStatement.executeQuery();
            //提前知道表里的数据类型
            while (set.next()){
                Int id = set.getInt("id");
                String name = set.getString("name");
                String sex = set.getString("sex");
                Date borndate = set.getDate("borndate");
                String phone = set.getString("phone");
                System.out.println(id + "\t" + name + "\t" + borndate + "\t" + phone);
            }
        } catch (SQLException e) {
            e.printStackTrace();
        } finally {
            //关闭资源
            JDBCUtils.close(set, preparedStatement, connection);
        }
    }
}
```