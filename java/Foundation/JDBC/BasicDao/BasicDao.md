```bash
ApDBUtils弊端:

1.DML语句固定,不能通过参数传入
2.select语句返回值类型不能固定, 需要使用泛型
3.表很多, 不能只通过一个Java类完成(之前都是只有一个jdbc01表)
```
三部分
```bash
1.domin(按表建类)(jdbc01.class)
2.DAO(完成CURD操作)(basicdao和jdbc01dao)
3.应用
```
```bash
目前的短板
1.还应该有业务层jdbc01Service(组织sql语句,并调用相应XxxDao((即控制多张表))完成需求)
2.界面层(调用service类得到结果, 获得数据)
```