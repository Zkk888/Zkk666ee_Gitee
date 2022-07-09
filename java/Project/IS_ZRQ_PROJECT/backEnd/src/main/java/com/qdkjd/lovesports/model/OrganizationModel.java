package com.qdkjd.lovesports.model;

import lombok.Data;

import java.util.Date;
import java.util.List;

/**
 * @author King
 * Created: 2021-09-12 13:55
 */
@Data
public class OrganizationModel extends PageRequestModel{
	private String id;
	private String code;
	private String name;
	private String parentId;
	private boolean isIndependent;
	private String orgType;
	private String path;
	private String remark;
	private int orderNo;
	private String customerId;
	private boolean isDelete;
	private Date updateDate;
	private String attr1;
	private String attr2;
	private String attr3;
	private String attr4;
	private String attr5;

	private List<OrganizationModel> children;
}
