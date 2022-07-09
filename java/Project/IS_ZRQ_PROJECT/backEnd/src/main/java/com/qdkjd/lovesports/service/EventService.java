package com.qdkjd.lovesports.service;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.EventDao;
import com.qdkjd.lovesports.model.EventModel;
import org.springframework.stereotype.Service;
import javax.annotation.Resource;
import java.util.List;

@Service
public class EventService {
	@Resource
	private EventDao eventDao;

	public PageInfo<EventModel> selects(EventModel eventModel){
		PageHelper.startPage(eventModel.getPageNum(), eventModel.getPageSize());
		List<EventModel> models = eventDao.selects(eventModel);
		return new PageInfo<>(models);
	}

	public void insert(EventModel eventModel){
		eventDao.insert(eventModel);
	}

	public void update(EventModel eventModel){
		eventDao.update(eventModel);
	}

	public void delete(EventModel eventModel){
		eventDao.delete(eventModel);
	}
}