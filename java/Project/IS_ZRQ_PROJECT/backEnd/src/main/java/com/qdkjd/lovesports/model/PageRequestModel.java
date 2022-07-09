package com.qdkjd.lovesports.model;

import lombok.Data;

@Data
public class PageRequestModel {
  private int pageNum = 1;
  private int pageSize = Integer.MAX_VALUE;
}
