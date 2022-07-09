package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.StudentModel;

/**
 * @author King
 * Created: 2021-09-13 17:38
 */
public interface StudentDao {
	/**
	 * 查询学生信息
	 * @param studentModel
	 * @return
	 */
	List<StudentModel> selects(StudentModel studentModel);

	/**
	 * 插入学生信息
	 * @param studentModel
	 * @return
	 */
	String insert(StudentModel studentModel);

	/**
	 * 更新学生信息
	 * @param studentModel
	 */
	void update(StudentModel studentModel);

	/**
	 * 删除学生信息
	 * @param studentModel
	 */
	void delete(StudentModel studentModel);

//	void dels(String ids);
}
