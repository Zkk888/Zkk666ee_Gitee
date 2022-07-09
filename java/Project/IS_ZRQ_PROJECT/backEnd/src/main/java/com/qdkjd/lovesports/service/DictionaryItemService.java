package com.qdkjd.lovesports.service;

import java.util.List;

import javax.annotation.Resource;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.DictionaryItemDao;
import com.qdkjd.lovesports.model.DictionaryItemModel;
import com.qdkjd.lovesports.model.DictionaryModel;

import org.springframework.stereotype.Service;

@Service
public class DictionaryItemService {
  @Resource
  private DictionaryItemDao dictionaryItemDao;

  public PageInfo<DictionaryItemModel> selects(DictionaryItemModel dictionaryItemModel, int pageNum, int pageSize){
    PageHelper.startPage(pageNum, pageSize);
    List<DictionaryItemModel> models = dictionaryItemDao.selects(dictionaryItemModel);
    return new PageInfo<>(models);
  }

  public List<DictionaryItemModel> selectByCategory(DictionaryModel dictionaryModel){
    return dictionaryItemDao.selectByCategory(dictionaryModel);
  }

  // public String insert(DictionaryItemModel dictionaryItemModel){
  //   return dictionaryItemDao.insert(dictionaryItemModel);
  // }

  // public void update(DictionaryItemModel dictionaryItemModel){
  //   dictionaryItemDao.update(dictionaryItemModel);
  // }

  // public void delete(DictionaryItemModel dictionaryItemModel){
  //   dictionaryItemDao.delete(dictionaryItemModel);
  // }
}
