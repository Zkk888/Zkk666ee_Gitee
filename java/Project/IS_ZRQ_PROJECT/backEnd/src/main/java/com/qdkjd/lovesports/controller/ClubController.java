package com.qdkjd.lovesports.controller;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.ClubModel;
import com.qdkjd.lovesports.service.ClubService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

import javax.annotation.Resource;

/**
 * @author King
 * Created: 2021-10-04 23:09
 */
@Controller
@RequestMapping("/club/")
public class ClubController {
	@Resource
	private ClubService clubService;

	@ResponseBody
	@RequestMapping("selectAll")
	public Result selectAll(){
		Integer pageNum = 1;
		Integer pageSize = 100;
		PageInfo<ClubModel> pageInfo = clubService.selectAll(pageNum, pageSize);

		return new Result(pageInfo);
	}

	@ResponseBody
	@RequestMapping("selects")
	public Result selects(@RequestBody ClubModel clubModel, @RequestBody Integer pageNum, @RequestBody Integer pageSize){
		PageInfo<ClubModel> pageInfo = clubService.selects(clubModel, pageNum, pageSize);
		return new Result(pageInfo);
	}

	@ResponseBody
	@RequestMapping("insert")
	public Result insert(@RequestBody ClubModel clubModel){
		clubService.insert(clubModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("update")
	public Result update(@RequestBody ClubModel clubModel){
		clubService.update(clubModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("delete")
	public Result delete(@RequestBody ClubModel clubModel){
		clubService.delete(clubModel);
		return Result.success();
	}
}
