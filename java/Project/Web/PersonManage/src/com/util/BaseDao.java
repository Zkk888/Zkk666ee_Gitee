package com.util;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
public class BaseDao {
	//增删改的必要条件  
	//sql语句
	//需要一些位置的条件   其实就是增删改条件  
	public int modifyData(String sql,Object [] obj) {
		Connection conn=ConnUtil.getConn2();
		int result=0;
		try {
			PreparedStatement ps=conn.prepareStatement(sql);
			for (int i = 0; i < obj.length; i++) {
				ps.setObject(i+1, obj[i]);
			}
			result=ps.executeUpdate();
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return result;
		
	}
	
	public ResultSet getDataByAny(String sql,Object [] obj) {
		Connection conn=ConnUtil.getConn2();
		ResultSet rs=null;
		try {
			PreparedStatement ps= conn.prepareStatement(sql);
			for (int i = 0; i < obj.length; i++) {
				ps.setObject(i+1, obj[i]);
			}
			rs=ps.executeQuery();
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return rs;
	}
}
