package com.Zkk666.JDBC.dao_.domin;

import java.util.Date;

public class jdbc01 {
    private Integer id;
    private String name;
    private String sex;
    private Date borndate;
    private String phone;
    public jdbc01(){}
    public jdbc01(Integer id, String name, String sex, Date borndate, String phone){
        this.id = id;
        this.borndate = borndate;
        this.name = name;
        this.sex = sex;
        this.phone = phone;
    }
    public void setName(String name) {
        this.name = name;
    }
    public String getName() {
        return name;
    }
    public Date getBorndate() {
        return borndate;
    }
    public void setBorndate(Date borndate) {
        this.borndate = borndate;
    }
    public Integer getId() {
        return id;
    }
    public void setId(Integer id) {
        this.id = id;
    }
    public String getPhone() {
        return phone;
    }
    public void setPhone(String phone) {
        this.phone = phone;
    }
    public String getSex() {
        return sex;
    }
    public void setSex(String sex) {
        this.sex = sex;
    }
}
