package DAO.impl;

import DAO.HeroDao;
import entity.Country;
import entity.Hero;
import utils.BaseDao;

import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class HeroDaoImpl extends BaseDao implements HeroDao {
    @Override
    public List<Hero> getAllHero() {
        String sql = "select hid,hname,hborndate,hstory,countryid from hero";
        ResultSet rs = this.getDataByAny(sql);
        List<Hero> list = new ArrayList<Hero>();
        try {
            while (rs.next()) {
                Hero hero = new Hero();
                hero.setHid(rs.getInt(1));
                hero.sethName(rs.getString(2));
                hero.sethBornDate(rs.getDate(3));
                hero.sethStory(rs.getString(4));
                hero.setCountryId(rs.getInt(5));
                list.add(hero);
            }
        } catch (SQLException e) {
            e.printStackTrace();
        }
        return list;
    }

    @Override
    public Hero getHeroByHid(int hid) {
        String sql = "select * from hero where hid = ?";
        ResultSet rs = this.getDataByAny(sql, hid);
        Hero hero = null;
        try {
            while (rs.next()) {
                hero = new Hero();
                hero.setHid(rs.getInt(1));
                hero.sethName(rs.getString(2));
                hero.sethBornDate(rs.getDate(3));
                hero.sethStory(rs.getString(4));
                hero.setCountryId(rs.getInt(5));

            }
        } catch (SQLException e) {
            e.printStackTrace();
        }
        return hero;
    }

    @Override
    public int updateHeroByHid(Hero hero) {
        String sql = "update hero set hname = ? , hborndate = ? , hStory = ? , countryid = ? where hid = ?";
        return this.modifyDataByAny(sql, hero.gethName(), hero.gethBornDate(), hero.gethStory(), hero.getCountryId(), hero.getHid());
    }

    @Override
    public int delHeroByHid(int hid) {
        String sql = "delete from hero where hid = ?";
        return this.modifyDataByAny(sql, hid);
    }

    @Override
    public List<Hero> getAllHeroAndCountry() {
        String sql = "select hero.hid,hero.hname,hero.hborndate,hero.countryid,hero.hstory,country.cname from hero,country where hero.countryid = country.cid";
        ResultSet rs = this.getDataByAny(sql);
        List<Hero> list = new ArrayList<Hero>();
        try {
            while (rs.next()) {
                Hero hero = new Hero();
                Country country = new Country();
                hero.setHid(rs.getInt("hid"));
                hero.sethName(rs.getString("hname"));
                hero.sethBornDate(rs.getDate("hborndate"));
                hero.sethStory(rs.getString("hstory"));
                hero.setCountryId(rs.getInt("countryid"));
                country.setcName(rs.getString("cname"));
                hero.setCountry(country);
                list.add(hero);
            }
        } catch (SQLException e) {
            e.printStackTrace();
        }
        return list;
    }

    @Override
    public int addHero(Hero hero) {
        String sql = "insert into hero(hname,hborndate,hstory,countryid) values (?,?,?,?)";
        return this.modifyDataByAny(sql, hero.gethName(), hero.gethBornDate(), hero.gethStory(), hero.getCountryId());

    }

    @Override
    public List<Hero> getAllHeroByPage(int pageNo, int pageSize) {
        String sql = "select hero.hid,hero.hname,hero.hborndate,hero.countryid,hero.hstory,country.cname from hero,country where hero.countryid = country.cid limit ?,?";
        ResultSet rs = this.getDataByAny(sql, (pageNo - 1) * pageSize, pageSize);
        List<Hero> list = new ArrayList<Hero>();
        try {
            while (rs.next()) {
                Hero hero = new Hero();
                Country country = new Country();
                hero.setHid(rs.getInt("hid"));
                hero.sethName(rs.getString("hname"));
                hero.sethBornDate(rs.getDate("hborndate"));
                hero.sethStory(rs.getString("hstory"));
                hero.setCountryId(rs.getInt("countryid"));
                country.setcName(rs.getString("cname"));
                hero.setCountry(country);
                list.add(hero);
            }
        } catch (SQLException e) {
            e.printStackTrace();
        }
        return list;
    }

    @Override
    public int getHeroCount() {
        String sql = "select count(1) from hero";
        ResultSet rs = this.getDataByAny(sql);
        int count = 0;
            try {
                while (rs.next()) {          //一直不为空就一直往下一行取
                    count = rs.getInt(1);
                }
            } catch (SQLException e) {
                e.printStackTrace();
            }
            return count;           //因为id 是自增的，所以取第一列最后一行
    }
}
