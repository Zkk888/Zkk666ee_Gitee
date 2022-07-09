package utils;

        import java.sql.Connection;
        import java.sql.DriverManager;
        import java.sql.SQLException;

        import javax.naming.Context;
        import javax.naming.InitialContext;
        import javax.naming.NamingException;
        import javax.sql.DataSource;

public class ConnUtil {
    static {
        try {
            Class.forName("com.mysql.jdbc.Driver");
        } catch(ClassNotFoundException e) {
            e.printStackTrace();
        }
    }

    public static Connection getConn() {
        Connection conn = null;
        try {
            conn=DriverManager.getConnection("jdbc:mysql://localhost:3306/tkm", "root", "zjr");
        }catch(SQLException e) {
            e.printStackTrace();
        }
        return conn;
    }
}

