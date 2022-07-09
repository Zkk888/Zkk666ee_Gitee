package com.qdkjd.lovesports.controller;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

import javax.annotation.Resource;

import com.qdkjd.lovesports.model.ResourceModel;
import com.qdkjd.lovesports.service.ResourceService;
import com.qdkjd.lovesports.utils.Result;

import java.util.List;

/**
 * @author King
 * Created: 2021-09-12 8:30
 */
@Controller
@RequestMapping("/menu/")
public class ResourceController {
	@Resource
	private ResourceService resourceService;

	@ResponseBody
	@RequestMapping("findMenuByUserName")
	public Result findResourceByUserName(@RequestBody String userName){
		List<ResourceModel> models = resourceService.findResourceByUserName(userName);

		return new Result(models);
	}

	@ResponseBody
	@RequestMapping("selectAll")
	public Result selectAll(){
		List<ResourceModel> models = resourceService.selectAll();

		return new Result(models);
	}

	@ResponseBody
	@RequestMapping("loadTree")
	public Result loadTree(){
		List<ResourceModel> models = resourceService.selectAll();
		return new Result(models);
	}
}
