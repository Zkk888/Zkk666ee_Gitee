package com.qdkjd.lovesports.model;

import java.sql.Date;

import lombok.Data;

@Data
public class EventModel extends PageRequestModel{
  private String id;
  private String clubId;
  private String matchName;
  private String matchType;
  private Date startTime;
  private Date endTime;
  private Date matchStartTime;
  private Date matchEndTime;
  private String matchExplain;
  private String userId;
  private Integer ifApply;
  private String addressId;
  private String remarks;
  private Date createtime;
  private Date updatetime;
  private Boolean release;
  
}
