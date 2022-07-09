package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.TeacherModel;

/**
 * @author King
 * Created: 2021-09-15 11:00
 */
public interface TeacherDao {
	List<TeacherModel> selects(TeacherModel teacherModel);

	void insert(TeacherModel teacherModel);

	void update(TeacherModel teacherModel);

	void delete(TeacherModel teacherModel);
}
