package com.qdkjd.lovesports.service;

import org.apache.commons.lang3.StringUtils;
import org.springframework.stereotype.Service;

import javax.annotation.Resource;

import com.qdkjd.lovesports.dao.ResourceDao;
import com.qdkjd.lovesports.model.ResourceModel;

import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;

/**
 * @author King
 * Created: 2021-09-12 8:29
 */
@Service
public class ResourceService {
	@Resource
	private ResourceDao resourceDao;

	public List<ResourceModel> findResourceByUserName(String userName){
		return resourceDao.findResourceByUserName(userName);
	}

	/**
	 * 查询菜单，然后分类
	 * @return
	 */
	public List<ResourceModel> selectAll(){
		List<ResourceModel> models = resourceDao.selectAll();
		List<ResourceModel> result = new ArrayList<>();
		result.addAll(models.stream().filter(x -> StringUtils.isEmpty(x.getParentId())).collect(Collectors.toList()));

		result.forEach(x -> selectChildren(x, models));

		return result;
	}

	private void selectChildren(ResourceModel resourceModel, List<ResourceModel> models){
		List<ResourceModel> children = models.stream().filter(x -> StringUtils.equals(x.getParentId(), resourceModel.getId())).collect(Collectors.toList());
		if(children == null || children.size() == 0){
			resourceModel.setChildren(new ArrayList<>());
			return;
		}

		children.forEach(x -> {
			selectChildren(x, models);
		});

		resourceModel.setChildren(children);
	}
}
