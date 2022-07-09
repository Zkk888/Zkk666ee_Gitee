package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.CourseModel;

/**
 * @author King
 * Created: 2021-09-15 8:40
 */
public interface CourseDao {

    /**
     * 获取所有的课程信息
     * @param courseModel
     * @return
     */
    List<CourseModel> selects(CourseModel courseModel);

    /**
     * 插入
     * @param courseModel
     */
    void insert(CourseModel courseModel);

    /**
     * 更新
     * @param courseModel
     */
    void update(CourseModel courseModel);

    /**
     * 删除
     * @param courseModel
     */
    void delete(CourseModel courseModel);
}
