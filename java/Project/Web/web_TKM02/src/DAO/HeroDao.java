package DAO;

import entity.Hero;

import java.util.List;

public interface HeroDao {
    List<Hero> getAllHero();
    Hero getHeroByHid(int hid);
    int updateHeroByHid(Hero hero);
    int delHeroByHid(int hid);
    List<Hero> getAllHeroAndCountry();
    int addHero(Hero hero);

    /**
     * limit ?,? 第一个参数是（页码 -1） * 页容量 第二个参数是页容量
     * 正好可以满足分页
     * 第一页 0,2   1
     * 第二页 2,2   2
     * 第三页 4,2   3
     *
     */
    List<Hero> getAllHeroByPage(int pageNo,int pageSize);
    int getHeroCount();

}
