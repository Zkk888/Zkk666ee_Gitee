package com.qdkjd.lovesports.controller;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.TeacherModel;
import com.qdkjd.lovesports.service.TeacherService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

import javax.annotation.Resource;

/**
 * @author King
 * Created: 2021-09-15 11:19
 */
@Controller
@RequestMapping("/teacher/")
public class TeacherController {
	@Resource
	private TeacherService teacherService;

	@ResponseBody
	@RequestMapping("selects")
	public Result selects(@RequestBody TeacherModel teacherModel, @RequestBody Integer pageNum, @RequestBody Integer pageSize){
		PageInfo<TeacherModel> pageInfo = teacherService.selects(teacherModel, pageNum, pageSize);
		return new Result(pageInfo);
	}

	@ResponseBody
	@RequestMapping("insert")
	public Result insert(@RequestBody TeacherModel teacherModel){
		teacherService.insert(teacherModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("update")
	public Result update(@RequestBody TeacherModel teacherModel){
		teacherService.update(teacherModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("delete")
	public Result delete(@RequestBody TeacherModel teacherModel){
		teacherService.delete(teacherModel);
		return Result.success();
	}
}
