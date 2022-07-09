package com.qdkjd.lovesports.model;

import lombok.Data;

@Data
public class DictionaryItemModel extends PageRequestModel{
  private String id;
  private String name;
  private String code;
  private String dictionaryId;
  private String description;
  private int sequence;
  private String category;
  private String data;
  private String standardCode;
  private String parentId;
  private int treeLevel;
  private String address;
  

}
