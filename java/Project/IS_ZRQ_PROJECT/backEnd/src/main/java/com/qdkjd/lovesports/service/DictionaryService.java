package com.qdkjd.lovesports.service;

import java.util.List;

import javax.annotation.Resource;

import com.github.pagehelper.PageHelper;
import com.github.pagehelper.PageInfo;
import com.qdkjd.lovesports.dao.DictionaryDao;
import com.qdkjd.lovesports.model.DictionaryModel;

import org.springframework.stereotype.Service;

@Service
public class DictionaryService {
  @Resource
  private DictionaryDao dictionaryDao;

  public PageInfo<DictionaryModel> selects(DictionaryModel dictionaryModel, int pageNum, int pageSize){
    PageHelper.startPage(pageNum, pageSize);
    List<DictionaryModel> models = dictionaryDao.selects(dictionaryModel);
    return new PageInfo<>(models);
  }

  public String insert(DictionaryModel dictionaryModel){
    return dictionaryDao.insert(dictionaryModel);
  }

  public void update(DictionaryModel dictionaryModel){
    dictionaryDao.update(dictionaryModel);
  }

  public void delete(DictionaryModel dictionaryModel){
    dictionaryDao.delete(dictionaryModel);
  }
}
