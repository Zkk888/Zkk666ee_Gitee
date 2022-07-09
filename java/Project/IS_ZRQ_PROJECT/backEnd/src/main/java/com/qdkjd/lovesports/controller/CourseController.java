package com.qdkjd.lovesports.controller;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.CourseModel;
import com.qdkjd.lovesports.service.CourseService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

import javax.annotation.Resource;

/**
 * @author King
 * Created: 2021-09-15 8:48
 */
@Controller
@RequestMapping("/course/")
public class CourseController {
    @Resource
	private CourseService courseService;

	@ResponseBody
	@RequestMapping("selects")
	public Result selects(@RequestBody CourseModel courseModel, @RequestBody Integer pageNum, @RequestBody Integer pageSize){
		PageInfo<CourseModel> pageInfo = courseService.selects(courseModel, pageNum, pageSize);
		return new Result(pageInfo);
	}

	@ResponseBody
	@RequestMapping("insert")
	public Result insert(@RequestBody CourseModel courseModel){
		courseService.insert(courseModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("update")
	public Result update(@RequestBody CourseModel courseModel){
		courseService.update(courseModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("delete")
	public Result delete(@RequestBody CourseModel courseModel){
		courseService.delete(courseModel);
		return Result.success();
	}
}
