package com.qdkjd.lovesports.model;

import lombok.Data;

import java.util.Date;

/**
 * @author King
 * Created: 2021-09-15 8:38
 */
@Data
public class CourseModel extends PageRequestModel{
	private String id;
	private String orgId;
	private String name;
	private String classifyId;
	private String classifyName;
	private String classlength;
	private int cridti;
	private Date createtime;
	private Date updatetime;
}
