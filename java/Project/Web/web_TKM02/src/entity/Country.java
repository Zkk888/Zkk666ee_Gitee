package entity;

public class Country {
    private int countryId;
    private String cName;

    public int getCountryId() {
        return countryId;
    }

    public String getcName() {
        return cName;
    }

    public void setCountryId(int countryId) {
        this.countryId = countryId;
    }

    public void setcName(String cName) {
        this.cName = cName;
    }

    public Country(){}

    @Override
    public String toString() {
        return "Country [countryId=" + countryId + ", cName" + cName + "]";
    }
}
