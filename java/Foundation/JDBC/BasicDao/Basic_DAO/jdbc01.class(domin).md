```java
import java.util.Date;

public class jdbc01 {
    private Integer id;
    private String name;
    private String sex;
    private String phone;
    private Date borndate;

    public jdbc01() {
        //无参构造器，底层反射用
    }
    public jdbc01(Integer id, String name, String sex, String phone, Date borndate) {
        this.borndate = borndate;
        this.id = id;
        this.name = name;
        this.sex = sex;
        this.phone = phone;
    }
    public void setSex(String sex) {
        this.sex = sex;
    }
    public String getSex() {
        return sex;
    }
    public void setPhone(String phone) {
        this.phone = phone;
    }
    public String getPhone() {
        return phone;
    }
    public void setId(Integer id) {
        this.id = id;
    }
    public Integer getId() {
        return id;
    }
    public void setBorndate(Date borndate) {
        this.borndate = borndate;
    }
    public Date getBorndate() {
        return borndate;
    }
    public String getName() {
        return name;
    }
    public void setName(String name) {
        this.name = name;
    }
}
```