package com.entity;

import java.sql.Date;

public class Person {
	private int pid;
	private String pname;
	private int page;
	private Date pbir;
	private String pwd;
	private int gradeid;
	private Grade grade;
	
	
	
	
	public Grade getGrade() {
		return grade;
	}
	public void setGrade(Grade grade) {
		this.grade = grade;
	}
	public int getGradeid() {
		return gradeid;
	}
	public void setGradeid(int gradeid) {
		this.gradeid = gradeid;
	}
	public int getPid() {
		return pid;
	}
	public void setPid(int pid) {
		this.pid = pid;
	}
	public String getPname() {
		return pname;
	}
	public void setPname(String pname) {
		this.pname = pname;
	}
	public int getPage() {
		return page;
	}
	public void setPage(int page) {
		this.page = page;
	}
	public Date getPbir() {
		return pbir;
	}
	public void setPbir(Date pbir) {
		this.pbir = pbir;
	}
	public String getPwd() {
		return pwd;
	}
	public void setPwd(String pwd) {
		this.pwd = pwd;
	}
	
	
	@Override
	public String toString() {
		return "Person [pid=" + pid + ", pname=" + pname + ", page=" + page + ", pbir=" + pbir + ", pwd=" + pwd + "]";
	}
	public Person(int pid, String pname, int page, Date pbir, String pwd, int gradeid) {
		this.pid = pid;
		this.pname = pname;
		this.page = page;
		this.pbir = pbir;
		this.pwd = pwd;
		this.gradeid = gradeid;
	}
	public Person() {
	}
	public Person(String pname, int page, Date pbir, String pwd, int gradeid) {
		this.pname = pname;
		this.page = page;
		this.pbir = pbir;
		this.pwd = pwd;
		this.gradeid = gradeid;
	}
	
	
	
	
	
	
	
	
	
	
}
