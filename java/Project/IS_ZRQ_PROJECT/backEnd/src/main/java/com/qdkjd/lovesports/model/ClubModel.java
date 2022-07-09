package com.qdkjd.lovesports.model;

import lombok.Data;

/**
 * @author King
 * Created: 2021-10-04 22:55
 */
@Data
public class ClubModel extends PageRequestModel{
	private String id;
	private String name;
	private String icon;
	private String iconName;
	private String introduction;
	private String orderNo;
	private String customerId;
	private boolean isMain;
	private String mangerId;
	private String address;
	private String phone;
	private String sports;
}
