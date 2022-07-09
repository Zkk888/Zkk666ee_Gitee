package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.ClubModel;

/**
 * @author King
 * Created: 2021-10-04 22:57
 */
public interface ClubDao {

	List<ClubModel> selectAll();

	List<ClubModel> selects(ClubModel clubModel);

	void insert(ClubModel clubModel);

	void update(ClubModel clubModel);

	void delete(ClubModel clubModel);
}
