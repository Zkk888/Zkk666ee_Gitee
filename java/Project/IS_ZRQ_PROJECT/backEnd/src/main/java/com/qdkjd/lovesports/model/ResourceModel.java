package com.qdkjd.lovesports.model;

import lombok.Data;

import java.util.Date;
import java.util.List;

/**
 * 菜单模型
 * @author King
 * Created: 2021-09-09 14:37
 */
@Data
public class ResourceModel extends PageRequestModel{
	private String id;
	private String funcId;
	private String customerId;
	private String name;
	private String description;
	private String identifier;
	private String menuIcon;
	private String url;
	private String category;
	private String parentId;
	private int orderNo;
	private boolean enabled;
	private Date updateDate;

	private List<ResourceModel> children;
}
