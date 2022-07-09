package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.DictionaryItemModel;
import com.qdkjd.lovesports.model.DictionaryModel;

public interface DictionaryItemDao {
  List<DictionaryItemModel> selects(DictionaryItemModel dictionaryItemModel);
  List<DictionaryItemModel>selectByCategory(DictionaryModel dictionaryModel);
  // String insert(DictionaryItemModel dictionaryItemModel);
  // void update(DictionaryItemModel dictionaryItemModel);
  // void delete(DictionaryItemModel dictionaryItemModel);
}
