package entity;

import java.util.Date;

public class Hero {
    private int hid;
    private String hName;
    private Date hBornDate;
    private String hStory;
    private int countryId;
    private String imgPath;
    private Country country;

    public Country getCountry() {
        return country;
    }

    public void setCountry(Country country) {
        this.country = country;
    }

    public void setHid(int hid) {
        this.hid = hid;
    }

    public void sethName(String hName) {
        this.hName = hName;
    }

    public void sethBornDate(Date hBornDate) {
        this.hBornDate = hBornDate;
    }

    public void sethStory(String hStory) {
        this.hStory = hStory;
    }

    public void setCountryId(int countryId) {
        this.countryId = countryId;
    }

    public void setImgPath(String imgPath) {
        this.imgPath = imgPath;
    }

    public int getHid() {
        return hid;
    }

    public String gethName() {
        return hName;
    }

    public Date gethBornDate() {
        return hBornDate;
    }

    public String gethStory() {
        return hStory;
    }

    public int getCountryId() {
        return countryId;
    }

    public String getImgPath() {
        return imgPath;
    }

    public Hero(int hid, String hName, Date hBornDate, String hStory, int countryId, String imgPath) {
        this.hid = hid;
        this.hName = hName;
        this.hBornDate = hBornDate;
        this.hStory = hStory;
        this.countryId = countryId;
        this.imgPath = imgPath;
    }
    public Hero(){}

    @Override
    public String toString() {
        return "Hero [hid=" + hid + ", hName" + ", hBornDate=" + hBornDate + ", hStory" + hStory + ", countryId=" + countryId + ", imgPath= " + imgPath + "]" ;
    }
    public Hero(int hid, String hName, Date hBornDate, String hStory, int countryId) {
        this.hid = hid;
        this.hName = hName;
        this.hBornDate = hBornDate;
        this.hStory = hStory;
        this.countryId = countryId;
    }

    public Hero(String hName, Date hBornDate, String hStory, int countryId) {
        this.hName = hName;
        this.hBornDate = hBornDate;
        this.hStory = hStory;
        this.countryId = countryId;
    }
}
