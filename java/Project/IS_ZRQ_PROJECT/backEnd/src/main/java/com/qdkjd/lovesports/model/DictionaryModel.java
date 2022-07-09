package com.qdkjd.lovesports.model;

import lombok.Data;

@Data
public class DictionaryModel extends PageRequestModel{
  private String id;
  private String name;
  private String code;
  private String description;
  private int isTree;
  private boolean enableChange;
  private String dictionaryGroupId;
  
}
