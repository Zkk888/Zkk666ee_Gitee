package com.qdkjd.lovesports.service;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.StudentDao;
import com.qdkjd.lovesports.model.StudentModel;

import org.springframework.stereotype.Service;

import javax.annotation.Resource;
import java.util.List;

/**
 * @author King
 * Created: 2021-09-13 20:57
 */
@Service
public class StudentService {
    @Resource
    private StudentDao studentDao;

    public PageInfo<StudentModel> selects(StudentModel studentModel, Integer pageNum, Integer pageSize){
        PageHelper.startPage(pageNum, pageSize);
        List<StudentModel> models = studentDao.selects(studentModel);
        PageInfo<StudentModel> pageInfo = new PageInfo<>(models);

        return pageInfo;
    }

    public void insert(StudentModel studentModel){
        studentDao.insert(studentModel);
    }

    public void update(StudentModel studentModel){
        studentDao.update(studentModel);
    }

    public void delete(StudentModel studentModel){
        studentDao.delete(studentModel);
    }
}
