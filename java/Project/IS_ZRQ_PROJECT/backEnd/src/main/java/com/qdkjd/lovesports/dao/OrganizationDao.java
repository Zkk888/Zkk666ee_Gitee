package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.OrganizationModel;

/**
 * @author King
 * Created: 2021-09-12 13:58
 */
public interface OrganizationDao {

	/**
	 * 获取所有的组织结构信息
	 * @return
	 */
	List<OrganizationModel> selectAll();
}
