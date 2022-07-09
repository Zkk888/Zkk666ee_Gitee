package com.qdkjd.lovesports.service;

import java.util.List;
import java.util.Date;
import javax.annotation.Resource;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.TrainDao;
import com.qdkjd.lovesports.model.TrainExtraModel;
import com.qdkjd.lovesports.model.TrainModel;

import org.springframework.stereotype.Service;

@Service
public class TrainService {
  @Resource
  private TrainDao trainDao;

  public PageInfo<TrainModel> selects(TrainModel trainModel){
		PageHelper.startPage(trainModel.getPageNum(), trainModel.getPageSize());
		List<TrainModel> models = trainDao.selects(trainModel);
		return new PageInfo<>(models);
	}

	public List<TrainExtraModel> selectAll(){
		List<TrainExtraModel> models = trainDao.selectAll();
		return models;
	}

	public void insert(String id, String trainName, Date trainStartTime,Date trainEndTime,String trainAddress,String manager,String personnel){
		trainDao.insert(id,  trainName, trainStartTime,trainEndTime,trainAddress,manager,personnel);
	}
	
	public void update( String trainName, Date trainStartTime,Date trainEndTime,String trainAddress,String manager,String personnel,String id){
		trainDao.update( trainName, trainStartTime,trainEndTime,trainAddress,manager,personnel,id);
	}

	public void delete(String id){
		trainDao.delete(id);
	}
}
