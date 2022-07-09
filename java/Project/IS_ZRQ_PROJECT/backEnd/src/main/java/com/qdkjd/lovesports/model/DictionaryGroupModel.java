package com.qdkjd.lovesports.model;

import lombok.Data;

@Data
public class DictionaryGroupModel extends PageRequestModel{
  private String id;
  private String name;
  private String code;
  private String parentId;
  private String description;
  
}
