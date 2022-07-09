package com.dao.impl;

import com.dao.GradeDao;
import com.util.BaseDao;

public class GradeDaoImpl extends BaseDao implements GradeDao{

	@Override
	public int delGradeById(int gid) {
		String sql="delete from grade where gid=?";
		return this.modifyData(sql, new Object[] {gid});
	}

}
