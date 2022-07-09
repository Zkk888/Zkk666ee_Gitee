1.JDBCUtils的弊端
```java
1.Java程序得到连接
2.发送select
3.返回resultset(和connection是关联的)
4.如果关闭连接connection，结果集resultset也不能用（不能取结果集）
5.但是不关闭连接会影响多并发情景
```
```java
1.resultset只能用一次，因为别的Java程序要用就得再连connection（但是当前Java程序不能关闭connection）
2.getString用的不爽
```
###韩顺平方法

```java
//1.把resultset中的列属性都封装到一个类中（名字可与表名相同）
//2.再放入ArrayList中，这样list和connection没关联，可实现复用

import java.util.ArrayList;

//Select用的是executeQuerry() 用ResultSet结果集对象接受
public class ApDBUtils {
    public ArrayList testSelect() {
        //1.得到连接
        Connection connection = null;
        //2.组织sql
        String sql = "SELECT * FROM actor";
        //3.创建PreparedStatement对象
        PreparedStatement preparedStatement = null;//扩大作用域，因为要在finally里面关闭
        ResultSet set = null;
        ArrayList<jdbc01> list = new ArrayList<>();
        try {
            connection = JDBCUtils.getConnection();
            PreparedStatement preparedStatement = connection.prepareStatement(sql);
            //执行,得到一个结果集
            set = preparedStatement.executeQuery();
            //提前知道表里的数据类型
            while (set.next()) {
                Int id = set.getInt("id");
                String name = set.getString("name");
                String sex = set.getString("sex");
                Date borndate = set.getDate("borndate");
                String phone = set.getString("phone");
                System.out.println(id + "\t" + name + "\t" + borndate + "\t" + phone);
                list.add(new jdbc01(id, name, borndate, sex, phone));
            }

            //————————————————————————————-
            //厉害之处1！！！！！！！！！
            for(jdbc01 jdbc : list){
                System.out.println(id.getId());
            }
            //————————————————————————————-
        } catch (SQLException e) {
            e.printStackTrace();
        } finally {
            //关闭资源
            JDBCUtils.close(set, preparedStatement, connection);
        }
        //————————————————————————————-
        return list;
        //(厉害之处！！！！)
        //————————————————————————————-
    }
}
```