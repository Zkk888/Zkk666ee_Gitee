package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.ResourceModel;

/**
 * @author King
 * Created: 2021-09-12 8:28
 */
public interface ResourceDao {
    /**
     * 根据用户名查询菜单信息
     * @param userName
     * @return
     */
    List<ResourceModel> findResourceByUserName(String userName);

    /**
     * 查询所有的菜单信息，测试用
     * @return
     */
    List<ResourceModel> selectAll();
}
