package utils;

        import java.sql.Connection;
        import java.sql.ResultSet;
        import java.sql.SQLException;
        import java.sql.PreparedStatement;

/**
 * 1.实现所有条件的查询
 * 2.实现所有条件的增删改
 * @author 醉瑜
 *
 */
public class BaseDao{
    /**
     * 需要实现所有条件的查询
     * 任何条件查询都需要两个必要条件
     * 查询所有的学生 select * from student
     * 1. sql语句
     * 2. sql语句中的参数
     * @return
     * 返回类型为ResultSet
     */

    public ResultSet getDataByAny(String sql ,Object...args) {
        //执行查询，先获取连接对象
        Connection conn= ConnUtil.getConn();
        ResultSet rs = null;
        try {
            PreparedStatement ps =  conn.prepareStatement(sql);
            for(int i = 0;i<args.length;i++) {
                ps.setObject(i+1, args[i]);
            }
            rs=ps.executeQuery();
        }catch(SQLException e) {
            e.printStackTrace();
        }
        return rs;

    }

    /**
     * 返回类型为 int
     * @param sql
     * @param args
     * @return
     */
    public int modifyDataByAny(String sql,Object...args) {
        Connection conn=ConnUtil.getConn();
        int result=0;
        try {
            PreparedStatement ps=conn.prepareStatement(sql);
            for (int i = 0; i < args.length; i++) {
                ps.setObject(i+1, args[i]);
            }
            result=ps.executeUpdate();
        } catch (SQLException e) {
            e.printStackTrace();
        }
        return result;
    }
}