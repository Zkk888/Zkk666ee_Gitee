package com.qdkjd.lovesports.model;

import lombok.Data;

import java.util.Date;

/**
 * @author King
 * Created: 2021-09-15 10:58
 */
@Data
public class TeacherModel extends PageRequestModel{
	private String teacherId;
	private String name;
	private boolean sex;
	private Date birthday;
	private Date enrollDate;
	private String jobNumber;
	private String password;
	private String userId;
	private String tel;
	private String orgId;
}
