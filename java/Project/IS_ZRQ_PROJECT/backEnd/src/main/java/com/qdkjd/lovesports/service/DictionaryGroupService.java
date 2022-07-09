package com.qdkjd.lovesports.service;

import java.util.List;

import javax.annotation.Resource;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.DictionaryGroupDao;
import com.qdkjd.lovesports.model.DictionaryGroupModel;

import org.springframework.stereotype.Service;

@Service
public class DictionaryGroupService {
  @Resource
  private DictionaryGroupDao dictionaryGroupDao;

  public PageInfo<DictionaryGroupModel> selects(DictionaryGroupModel dictionaryGroupModel){
    PageHelper.startPage(dictionaryGroupModel.getPageNum(), dictionaryGroupModel.getPageSize());
    List<DictionaryGroupModel> models = dictionaryGroupDao.selects(dictionaryGroupModel);
    return new PageInfo<>(models);
  }

  public String insert(DictionaryGroupModel dictionaryGroupModel){
    return dictionaryGroupDao.insert(dictionaryGroupModel);
  }

  public void update(DictionaryGroupModel dictionaryGroupModel){
    dictionaryGroupDao.update(dictionaryGroupModel);
  }

  public void delete(DictionaryGroupModel dictionaryGroupModel){
    dictionaryGroupDao.delete(dictionaryGroupModel);
  }
}
