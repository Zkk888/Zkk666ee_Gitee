package com.qdkjd.lovesports.controller;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.EventModel;
import com.qdkjd.lovesports.service.EventService;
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
@RequestMapping("/event/")
public class EventController {
	@Resource
	private EventService eventService;

	@ResponseBody
	@RequestMapping("selects")
	public Result selects(@RequestBody EventModel eventModel){
		PageInfo<EventModel> pageInfo = eventService.selects(eventModel);
		return new Result(pageInfo);
	}

	@ResponseBody
	@RequestMapping("insert")
	public Result insert(@RequestBody EventModel eventModel){
		eventService.insert(eventModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("update")
	public Result update(@RequestBody EventModel eventModel){
		eventService.update(eventModel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("delete")
	public Result delete(@RequestBody EventModel eventModel){
		eventService.delete(eventModel);
		return Result.success();
	}
}
