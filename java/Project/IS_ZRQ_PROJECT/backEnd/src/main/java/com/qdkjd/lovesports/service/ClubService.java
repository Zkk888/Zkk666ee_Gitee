package com.qdkjd.lovesports.service;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.ClubDao;
import com.qdkjd.lovesports.model.ClubModel;

import org.springframework.stereotype.Service;

import javax.annotation.Resource;
import java.util.List;

/**
 * @author King
 * Created: 2021-10-04 22:58
 */
@Service
public class ClubService {
	@Resource
	private ClubDao clubDao;

	public PageInfo<ClubModel> selectAll(Integer pageNum, Integer pageSize){
		PageHelper.startPage(pageNum, pageSize);
		List<ClubModel> models = clubDao.selectAll();
		return new PageInfo<>(models);
	}

	public PageInfo<ClubModel> selects(ClubModel clubModel, Integer pageNum, Integer pageSize){
		PageHelper.startPage(pageNum, pageSize);
		List<ClubModel> models = clubDao.selects(clubModel);
		return new PageInfo<>(models);
	}

	public void insert(ClubModel clubModel){
		clubDao.insert(clubModel);
	}

	public void update(ClubModel clubModel){
		clubDao.update(clubModel);
	}

	public void delete(ClubModel clubModel){
		clubDao.delete(clubModel);
	}
}
