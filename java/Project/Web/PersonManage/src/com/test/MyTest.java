package com.test;


import org.junit.jupiter.api.Test;

import com.service.GradeService;
import com.service.impl.GradeServiceImpl;

class MyTest {

	@Test
	void test() {
		GradeService gs=new GradeServiceImpl();
		gs.delGradeById(2);
	}

}
