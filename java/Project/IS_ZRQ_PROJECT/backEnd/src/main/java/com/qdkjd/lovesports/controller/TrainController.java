package com.qdkjd.lovesports.controller;

import javax.annotation.Resource;

import java.util.Date;
import java.util.List;

import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.model.TrainExtraModel;
import com.qdkjd.lovesports.model.TrainModel;
import com.qdkjd.lovesports.service.TrainService;
import com.qdkjd.lovesports.utils.Result;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseBody;

@Controller
@RequestMapping("/train/")
public class TrainController {
  @Resource
  private TrainService trainService;

	@ResponseBody
	@RequestMapping("selects")
	public Result selects(@RequestBody TrainModel trainModel){
		PageInfo<TrainModel> pageInfo = trainService.selects(trainModel);
		return new Result(pageInfo);
	}

	@ResponseBody
	@RequestMapping("selectAll")
	public Result selectAll(){
			List<TrainExtraModel> models = trainService.selectAll();
			return new Result(models);
	}




  @ResponseBody
	@RequestMapping("insert")
	public Result insert(@RequestBody TrainModel trainModel){
		String id = trainModel.getId();
		String trainName = trainModel.getTrainName();
		Date trainStartTime = trainModel.getTrainStartTime();
		Date trainEndTime = trainModel.getTrainEndTime();
		String trainAddress = trainModel.getTrainAddress();
		String manager = trainModel.getManager();
		String personnel = trainModel.getPersonnel();
		trainService.insert(id,  trainName, trainStartTime,trainEndTime,trainAddress,manager,personnel);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("update")
	public Result update(@RequestBody TrainModel trainModel){
		String trainName = trainModel.getTrainName();
		Date trainStartTime = trainModel.getTrainStartTime();
		Date trainEndTime = trainModel.getTrainEndTime();
		String trainAddress = trainModel.getTrainAddress();
		String manager = trainModel.getManager();
		String personnel = trainModel.getPersonnel();
		String id = trainModel.getId();
		trainService.update( trainName, trainStartTime,trainEndTime,trainAddress,manager,personnel,id);
		return Result.success();
	}

	@ResponseBody
	@RequestMapping("delete")
	public Result delete(@RequestBody TrainModel trainModel ){
		String id = trainModel.getId();
		trainService.delete(id);
		return Result.success();
	}
}
