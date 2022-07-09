package com.qdkjd.lovesports.controller;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.StudentModel;
import com.qdkjd.lovesports.service.StudentService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

import javax.annotation.Resource;

/**
 * @author King
 * Created: 2021-09-13 20:59
 */
@Controller
@RequestMapping("/student/")
public class StudentController {
	@Resource
	private StudentService studentService;

	@ResponseBody
	@RequestMapping("selects")
	public Result selects(@RequestBody StudentModel studentModel, @RequestBody Integer pageNum, @RequestBody Integer pageSize){
		PageInfo<StudentModel> models = studentService.selects(studentModel, pageNum, pageSize);
		return new Result(models);
	}

	@ResponseBody
	@RequestMapping("insert")
	public Result insert(@RequestBody StudentModel studentModel){
		studentService.insert(studentModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("update")
	public Result update(@RequestBody StudentModel studentModel){
		studentService.update(studentModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("delete")
	public Result delete(@RequestBody StudentModel studentModel){
		studentService.delete(studentModel);
		return Result.success();
	}
}
