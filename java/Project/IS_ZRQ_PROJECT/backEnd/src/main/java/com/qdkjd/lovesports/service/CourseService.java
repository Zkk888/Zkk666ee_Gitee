package com.qdkjd.lovesports.service;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.CourseDao;
import com.qdkjd.lovesports.model.CourseModel;

import org.springframework.stereotype.Service;

import javax.annotation.Resource;
import java.util.List;

/**
 * @author King
 * Created: 2021-09-15 8:45
 */
@Service
public class CourseService {
    @Resource
    private CourseDao courseDao;

    public PageInfo<CourseModel> selects(CourseModel courseModel, Integer pageNum, Integer pageSize){
        PageHelper.startPage(pageNum, pageSize);
        List<CourseModel> models = courseDao.selects(courseModel);
        return new PageInfo<>(models);
    }

    public void insert(CourseModel courseModel){
        courseDao.insert(courseModel);
    }

    public void update(CourseModel courseModel){
        courseDao.update(courseModel);
    }

    public void delete(CourseModel courseModel){
        courseDao.delete(courseModel);
    }
}
