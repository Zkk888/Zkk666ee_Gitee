package com.dao.impl;

import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

import com.dao.PersonDao;
import com.entity.Grade;
import com.entity.Person;
import com.util.BaseDao;

public class PersonDaoImpl extends BaseDao implements PersonDao {

	@Override
	public boolean login(String pname, String pwd) {
		String sql="select * from person where pname=? and pwd=?";
		ResultSet  rs=this.getDataByAny(sql, new Object[] {pname,pwd});
		boolean flag=false;
		try {
			while(rs.next()) {
				flag=true;
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return flag;
	}

	@Override
	public int register() {
		// TODO Auto-generated method stub
		return 0;
	}

	@Override
	public int getPersonCountByGid(int gradeid) {
		String sql="select count(1) from person where gradeid=?";
		ResultSet rs=this.getDataByAny(sql, new Object[] {gradeid});
		int count=0;
		try {
			while(rs.next()) {
				count=rs.getInt(1);
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return count;
	}

	@Override
	public List<Person> getAllPerson() {
		String sql="select * from person";
		ResultSet rs=this.getDataByAny(sql, new Object[] {});
		List<Person> list=new ArrayList<Person>();
		try {
			while(rs.next()) {
				Person p=new Person();
				p.setPid(rs.getInt(1)); 
				p.setPname(rs.getString(2));
				p.setPage(rs.getInt(3));
				p.setPbir(rs.getDate(4));
				p.setPwd(rs.getString(5));
				p.setGradeid(rs.getInt(6));
				list.add(p);
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return list;
	}

	@Override
	public int delPersonById(int pid) {
		String sql="delete from person where pid=?";
		return this.modifyData(sql, new Object[] {pid});
	}

	@Override
	public Person getPersonById(int pid) {
		String sql="select * from person where pid=?";
		ResultSet rs=this.getDataByAny(sql, new Object[] {pid});
		Person p=new Person();
		try {
			while(rs.next()) {
				p.setPid(rs.getInt(1));
				p.setPname(rs.getString(2));
				p.setPage(rs.getInt(3));
				p.setPbir(rs.getDate(4));
				p.setPwd(rs.getString(5));
				p.setGradeid(rs.getInt(6));
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return p;
	}
	
	public int updatePersonById(Person person) {
		String sql="update person set pname=?,page=?,pbir=?,gradeid=? where pid=?";
		return this.modifyData(sql, new Object[] {person.getPname(),person.getPage(),person.getPbir(),person.getGradeid(),person.getPid()});
	}
	
	
	public int addPerson(Person person) {
		String sql="insert into person(pname,page,pbir,pwd,gradeid) values(?,?,?,?,?)";
		return this.modifyData(sql, new Object[] {person.getPname(),person.getPage(),person.getPbir(),person.getPwd(),person.getGradeid()});
	}
	
	public   List<Person>   getPersonAndGrade(){
		String sql="select pid,pname,page,pbir,pwd,grade.gname from person ,grade where person.gradeid=grade.gid";
		ResultSet rs=this.getDataByAny(sql, new Object[] {});
		List<Person> list=new ArrayList<Person>();
		try {
			while(rs.next()) {
				Person person=new Person();
				person.setPid(rs.getInt(1));
				person.setPname(rs.getString(2));
				person.setPage(rs.getInt(3));
				person.setPbir(rs.getDate(4));
				person.setPwd(rs.getString(5));
				Grade grade=new Grade();
				grade.setGname(rs.getString(6));
				person.setGrade(grade);
				list.add(person);
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return list;
	}
	
	//假如我们现在每一页显示2条数据   第1页的sql语句怎么写
	//0,2     1      页码-1*页容量
	//2,2     2
	//4,2     3
	//6,2     4
	
	public  List<Person>   getPersonByPage(int pageNo,int pageSize){
		//limit关键字永远放在sql语句的最后  
		String sql="select * from person,grade where person.gradeid=grade.gid  limit ?,?";
		ResultSet rs=this.getDataByAny(sql, new Object[] {(pageNo-1)*pageSize,pageSize});
		List<Person> list=new ArrayList<Person>();
		try {
			while(rs.next()) {
				Person person=new Person();
				person.setPid(rs.getInt(1));
				person.setPname(rs.getString(2));
				person.setPage(rs.getInt(3));
				person.setPbir(rs.getDate(4));
				person.setPwd(rs.getString(5));
				Grade grade=new Grade();
				grade.setGname(rs.getString(6));
				person.setGrade(grade);
				list.add(person);
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return list;
	}
	
	public int getPersonCount() {
		String sql="select count(1) from person";
		ResultSet rs=this.getDataByAny(sql, new Object[] {});
		int count=0;
		try {
			while(rs.next()) {
				count=rs.getInt(1);
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return count;
	}
	
	
	public List<Person> getPersonByPageAndFuzzy(int pageNo,int pageSize,StringBuffer condition){
		String sql="select * from person,grade where person.gradeid=grade.gid "+condition+" limit ?,?";
		ResultSet rs=this.getDataByAny(sql, new Object[] {(pageNo-1)*pageSize,pageSize});
		List<Person> list=new ArrayList<Person>();
		try {
			while(rs.next()) {
				Person person=new Person();
				person.setPid(rs.getInt(1));
				person.setPname(rs.getString(2));
				person.setPage(rs.getInt(3));
				person.setPbir(rs.getDate(4));
				person.setPwd(rs.getString(5));
				Grade grade=new Grade();
				grade.setGname(rs.getString(6));
				person.setGrade(grade);
				list.add(person);
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return list;
	}
	
	public boolean getPersonByName(Person person) {
		String sql="select * from person where pname=?";
		ResultSet rs=this.getDataByAny(sql, new Object[] {person.getPname()});
		try {
			while(rs.next()) {
				return false;
			}
		} catch (SQLException e) {
			e.printStackTrace();
		}
		return true;
	}
	
	
	

}
