package com.service;

import java.util.List;

import com.entity.Person;

public interface PersonService {
	//服务层  业务逻辑
	public boolean login(String pname,String pwd);
	
	public List<Person> getAllPerson();
	
	public int delPersonById(int pid);
	
	public Person getPersonById(int pid);
	
	public int updatePersonById(Person person);
	
	public int addPerson(Person person);
	
	public   List<Person>   getPersonAndGrade();
	
	public  List<Person>   getPersonByPage(int pageNo,int pageSize);
	
	public int getPersonCount();
	
	public List<Person> getPersonByPageAndFuzzy(int pageNo,int pageSize,StringBuffer condition);
	
	public boolean getPersonByName(Person person);
	
}
