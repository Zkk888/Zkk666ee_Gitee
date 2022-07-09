package com.service.impl;

import java.util.List;

import com.dao.PersonDao;
import com.dao.impl.PersonDaoImpl;
import com.entity.Person;
import com.service.PersonService;

public class PersonServiceImpl implements PersonService{

	private PersonDao pd=new PersonDaoImpl();
	@Override
	public boolean login(String pname, String pwd) {
		return pd.login(pname, pwd);
	}
	
	public List<Person> getAllPerson(){
		return pd.getAllPerson();
	}
	
	public int delPersonById(int pid) {
		return pd.delPersonById(pid);
	}
	
	public Person getPersonById(int pid) {
		return pd.getPersonById(pid);
	}
	
	public int updatePersonById(Person person) {
		return pd.updatePersonById(person);
	}
	
	public int addPerson(Person person) {
		return pd.addPerson(person);
	}
	
	public   List<Person>   getPersonAndGrade(){
		return pd.getPersonAndGrade();
	}
	
	public  List<Person>   getPersonByPage(int pageNo,int pageSize){
		return pd.getPersonByPage(pageNo, pageSize);
	}
	
	public int getPersonCount() {
		return pd.getPersonCount();
	}
	
	public List<Person> getPersonByPageAndFuzzy(int pageNo,int pageSize,StringBuffer condition){
		return pd.getPersonByPageAndFuzzy(pageNo, pageSize, condition);
	}
	
	public boolean getPersonByName(Person person) {
		return pd.getPersonByName(person);
	}

}
