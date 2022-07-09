package com.dao;

import java.util.List;

import com.entity.Person;

public interface PersonDao {
	/**
	 * 这个接口负责所有的Person表的增删改查操作
	 */
	
	
	/**
	 * 登录
	 * @param pname  用户名
	 * @param pwd 密码
	 * @return    boolean
	 */
	public boolean login(String pname,String pwd);
	
	public int register();
	
	//编写一个用于统计班级人数的方法   根据班级编号  
	public int getPersonCountByGid(int gradeid);
	
	
	public int delPersonById(int pid);
	
	public   Person   getPersonById(int pid);
	
	public int updatePersonById(Person person);
	
	public int addPerson(Person person);
	
	//分析sql语句  分析完以后  就知道 需不需要参数了  
	//
	public   List<Person>   getPersonAndGrade();
	
	public List<Person> getAllPerson();
	//分页显示数据  减轻服务器压力的  同时又增加了用户体验  
	//分页显示需不需要参数？      limit  m+1,n
	public  List<Person>   getPersonByPage(int pageNo,int pageSize);
	
	public int getPersonCount();
	
	
	public List<Person> getPersonByPageAndFuzzy(int pageNo,int pageSize,StringBuffer condition);
	
	public boolean getPersonByName(Person person);
}
