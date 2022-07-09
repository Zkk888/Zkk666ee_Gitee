package com.service.impl;

import com.dao.GradeDao;
import com.dao.PersonDao;
import com.dao.impl.GradeDaoImpl;
import com.dao.impl.PersonDaoImpl;
import com.service.GradeService;

public class GradeServiceImpl implements GradeService{

	GradeDao gd=new GradeDaoImpl();
	PersonDao pd=new PersonDaoImpl();
	@Override
	public boolean delGradeById(int gid) {
		if(pd.getPersonCountByGid(gid)==0) {
			gd.delGradeById(gid);
			return true;
		}else {
			System.out.println("当前班级还有人 不能删除");
		}
		return false;
	}

}
