package com.qdkjd.lovesports.service;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.TeacherDao;
import com.qdkjd.lovesports.model.TeacherModel;

import org.springframework.stereotype.Service;

import javax.annotation.Resource;
import java.util.List;

/**
 * @author King
 * Created: 2021-09-15 11:16
 */
@Service
public class TeacherService {
	@Resource
	private TeacherDao teacherDao;

	public PageInfo<TeacherModel> selects(TeacherModel teacherModel, Integer pageNum, Integer pageSize){
		PageHelper.startPage(pageNum, pageSize);
		List<TeacherModel> models = teacherDao.selects(teacherModel);
		return new PageInfo<>(models);
	}

	public void insert(TeacherModel teacherModel){
		teacherDao.insert(teacherModel);
	}

	public void update(TeacherModel teacherModel){
		teacherDao.update(teacherModel);
	}

	public void delete(TeacherModel teacherModel){
		teacherDao.delete(teacherModel);
	}
}
