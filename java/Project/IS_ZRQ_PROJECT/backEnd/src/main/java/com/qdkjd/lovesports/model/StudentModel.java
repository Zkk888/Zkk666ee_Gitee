package com.qdkjd.lovesports.model;

import lombok.Data;

import java.util.Date;

/**
 * @author King
 * Created: 2021-09-13 16:57
 */
@Data
public class StudentModel extends PageRequestModel{
	private String studentId;
	private String name;
	private String studentNumber;
	private String password;
	private String tel;
	private String grade;
	private String classes;
	private String adminssionDate;
	private String department;
	private String university;
	private int sex;
	private Date birthday;
	private String userId;
	private String specialty;
	private String orgId;
}
