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
        String sql = "UPDATE actor SET name = ? WHERE id = ?";
//3.创建PreparedStatement对象
        PreparedStatement preparedStatement = null;//扩大作用域，因为要在finally里面关闭
        try {
            connection = JDBCUtilsByDruid.getConnection();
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
            JDBCUtilsByDruid.close(null, preparedStatement, connection);
        }
    }
}
```