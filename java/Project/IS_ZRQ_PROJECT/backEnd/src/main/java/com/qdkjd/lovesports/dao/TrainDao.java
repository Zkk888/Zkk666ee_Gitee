package com.qdkjd.lovesports.dao;

import java.util.List;
import java.util.Date;
import com.qdkjd.lovesports.model.TrainModel;
import com.qdkjd.lovesports.model.TrainExtraModel;
public interface TrainDao {

	List<TrainModel> selects(TrainModel trainModel);

	List<TrainExtraModel> selectAll();

	void insert(String id, String trainName, Date trainStartTime,Date trainEndTime,String trainAddress,String manager,String personnel);

	void update( String trainName, Date trainStartTime,Date trainEndTime,String trainAddress,String manager,String personnel,String id);

	void delete(String id);

}
