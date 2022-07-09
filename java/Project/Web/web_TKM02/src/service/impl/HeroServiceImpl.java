package service.impl;

import DAO.HeroDao;
import DAO.impl.HeroDaoImpl;
import entity.Hero;
import service.HeroService;

import java.util.List;

public class HeroServiceImpl implements HeroService {
    HeroDao heroDao = new HeroDaoImpl();
    @Override
    public List<Hero> getAllHero() {
        return heroDao.getAllHero();
        //我servlet不调用DAO，调用Service
    }

    @Override
    public Hero getHeroByHid(int hid) {
        return heroDao.getHeroByHid(hid);
    }

    @Override
    public int updateHeroByHid(Hero hero) {
        return heroDao.updateHeroByHid(hero);
    }

    @Override
    public int delHeroByHid(int hid) {
        return heroDao.delHeroByHid(hid);
    }

    @Override
    public List<Hero> getAllHeroAndCountry() {
        return heroDao.getAllHeroAndCountry();
    }

    @Override
    public int addHero(Hero hero) {
        return heroDao.addHero(hero);
    }

    @Override
    public List<Hero> getAllHeroByPage(int pageNo, int pageSize) {
        return heroDao.getAllHeroByPage(pageNo,pageSize);
    }

    @Override
    public int getHeroCount() {
        return heroDao.getHeroCount();
    }
}
