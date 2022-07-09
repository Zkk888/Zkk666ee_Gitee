package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.DictionaryModel;

public interface DictionaryDao {
  List<DictionaryModel> selects(DictionaryModel dictionaryModel);
  String insert(DictionaryModel dictionaryModel);
  void update(DictionaryModel dictionaryModel);
  void delete(DictionaryModel dictionaryModel);
}
