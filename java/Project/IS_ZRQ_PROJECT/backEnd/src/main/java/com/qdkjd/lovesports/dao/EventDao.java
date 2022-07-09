package com.qdkjd.lovesports.dao;
import java.util.List;
import com.qdkjd.lovesports.model.EventModel;

public interface EventDao {
  
	List<EventModel> selects(EventModel eventModel);

	void insert(EventModel eventModel);

	void update(EventModel eventModel);

	void delete(EventModel eventModel);
}
