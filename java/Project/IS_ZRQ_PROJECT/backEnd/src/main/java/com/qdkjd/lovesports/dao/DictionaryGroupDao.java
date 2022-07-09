package com.qdkjd.lovesports.dao;

import java.util.List;

import com.qdkjd.lovesports.model.DictionaryGroupModel;

public interface DictionaryGroupDao {
  List<DictionaryGroupModel> selects(DictionaryGroupModel dictionaryGroupModel);
  String insert(DictionaryGroupModel dictionaryGroupModel);
  void update(DictionaryGroupModel dictionaryGroupModel);
  void delete(DictionaryGroupModel dictionaryGroupModel);
}
