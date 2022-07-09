package com.qdkjd.lovesports.service;

import org.apache.commons.lang3.StringUtils;
import org.springframework.stereotype.Service;

import javax.annotation.Resource;

import com.qdkjd.lovesports.dao.OrganizationDao;
import com.qdkjd.lovesports.model.OrganizationModel;

import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;

/**
 * @author King
 * Created: 2021-09-12 13:59
 */
@Service
public class OrganizationService {
	@Resource
	private OrganizationDao organizationDao;

	public List<OrganizationModel> selectAll(){
		List<OrganizationModel> models = organizationDao.selectAll();

		return models;
	}

	public List<OrganizationModel> selectTree(){
		List<OrganizationModel> models = organizationDao.selectAll();
		List<OrganizationModel> result = new ArrayList<>();

		result.addAll(models.stream().filter(x -> StringUtils.isEmpty(x.getParentId())).collect(Collectors.toList()));
		models.removeAll(result);

		result.forEach(x -> {
			selectChildren(x, models);
		});

		return result;
	}

	private void selectChildren(OrganizationModel organizationModel, List<OrganizationModel> models){
		List<OrganizationModel> children = models.stream().filter(x -> StringUtils.equals(x.getParentId(), organizationModel.getId())).collect(Collectors.toList());
		if(children == null || children.size() == 0){
			return;
		}

		models.removeAll(children);
		children.forEach(x ->{
			selectChildren(x, models);
		});

		organizationModel.setChildren(children);
	}
}
