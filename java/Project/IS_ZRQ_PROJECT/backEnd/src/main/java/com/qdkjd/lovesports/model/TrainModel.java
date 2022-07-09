package com.qdkjd.lovesports.model;

import java.util.Date;

import lombok.Data;

@Data
public class TrainModel extends PageRequestModel{    // extends PageRequestModel就有了page
  private String id;
  private String clubId;
  private String clubTeamId;
  private String trainName;
  private String trainClassify;
  private Date trainStartTime;
  private Date trainEndTime;
  private String trainAddress;
  private double trainTime;
  private String manager;
  private String personnel;
  private String creater;
  private Date createTime;
  private Date updateTime;
  private String managerId;
  private String personnelId;
}
