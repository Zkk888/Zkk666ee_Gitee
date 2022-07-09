package service;

import entity.Hero;

import java.util.List;

public interface HeroService {
    List<Hero> getAllHero();
    Hero getHeroByHid(int hid);
    int updateHeroByHid(Hero hero);
    int delHeroByHid(int hid);
    List<Hero> getAllHeroAndCountry();
    int addHero(Hero hero);
    List<Hero> getAllHeroByPage(int pageNo, int pageSize);
    int getHeroCount();
}
