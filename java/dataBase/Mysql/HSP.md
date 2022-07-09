##数据库
##字符串用单引号
####用sqlyog连接时注意先开启MySQL
####SELECT中的逗号
####SELECT中AS ,FROM中用空格 
```aidl
1.mysqld.exe是DBMS最重要组成部分，在3306网络端口监听
2.数据库在data目录里，表在每个数据库里
3.MySQL数据库-表的本质仍然是文件
4.表中每一行映射到Java里是一个对象
1.CHARACTER SET 字符集(默认utf8)
2.COLLATE 检验规则   utf8_bin区分大小写
                    utf8_general_ci不区分大小写(默认不区分大小写)
3.*即所有字段（一行的所有列）！！！！！
1.创建数据库，表时用反引号规避关键字
2.备份指令在Dos下执行（不用进入mysql）
3.恢复指令（第二种 将bak.sql复制到查询编辑器中执行）
```
***
##表
```aidl
1.创建表是创建在指定数据库下，不是单独存在
2.数据类型（列类型）(n个字节就是2的8n次-1)
3.bit类型按给出的字节数分配大小
4.DECIMAL[M,D]：M是字节数，D是小数点后面的位数(特别大)
5.char和varchar：不同编码方式一个字符占用字节数不同（这个说的是字符）
6.char 0-255   
  varchar最大是65532字节（65535-3（预留3个字节存放数据的大小））
7.65532/3 = 21844(utf8)  gbk:32766 所以varcahr 0-21844
8.字符不管中英文（回顾以前！!!）
9.char是定长，varchar是变长
```
```mysql
1.日期：DATE,DATETIME,TIMESTAMP ('2021-5-16 10:16:32'就是一个时间戳)
       login_time TIMESTAMP
            NOT NULL DEFAULT CURRENT_TIMESTAMP
            ON UPDATE CURRENT_TIMESTAMP
            (自动更新为当前时间)
2.     ALTER TABLE 增删改列属性
       修改表名：Rename table 旧名字 to 新名字;
       修改表字符集：alter table 表名 character set 字符集;
3.     CRUD语句 增删改查数据
    INSERT：字符和日期型数据应包含在单引号中
    DELETE：不能删除一行的单独一列数据，只能置空（用UPATE!）
            只能删除数据，不能删除表（用DROP TABLE删除表 ）
```
##函数
###统计函数
```mysql
统计函数：
    1.COUNT:
            count(*)
            count(列)统计满足条件的某列有多少个，排除为null的情况
    2.SUM:
            满足条件的和！！！
            只对数值起作用
    3.AVG:只对数值起作用
    4.MAX/MIN:只对数值起作用
    5.分组统计：
             GROUP BY:理解分组，每个数据在各自的组（一个组有多个数据）
             HAVING: 对分组后的数据进行过滤（再补充条件）
```
###字符串函数
```mysql
1.CHARSET(str)  返回str列字符集
2.CONCAT(string1,srtring2,……)  将多列连接为一列
3.INSTR(string,substring)  返回substring在string中出现的位置，不存在则返回0
4.UCASE(string2)  列转换为大写
5.LCASE(string2)  列转换为小写
6.LEFT/RIGHT(strng2,length)  从string2列中的左边/右边起取length个字符
7.LENGTH(string)  string长度（按照字节）
8.REPLACE(str,search_str,replace_str)  在str列中用replace_str替换search_str
9.STRCMP(string1,string2) 逐字符比较两字符串大小（1>2 返回1，1<2 返回-1）
10.SUBSTRING(str,position [,length])  从str列中的position开始[从一开始计算]，取length个字符
11.LTRIM/RTRIM/TRIM()  去除前端或者后端或者两端的空格  
```
###数学函数
```mysql
1.ABS(sum)  取绝对值
2.BIN(十进制数) 十进制转二进制
3.CEILING(number2)  向上取比numbere2大的最小整数
4.FLOOR(number2)  向下取比number2小的最小整数
5.CONV(数，原进制，要转进制)  进制转换
6.FORMAT(number,保留小数位数) 四舍五入
7.HEX(number)  转十六进制
8.LEAST(number1，number2，……)  取最小数
9.MOD(numerator,denominator)  取模  
10.RAND([seed])  返回随机数（加上一个数产生固定的随机数）
```
###日期函数
```mysql
1.CURRENT_DATE()  日期
2.CURRRENT_TIME()  时间
3.CURRENT_TIMESTAMP() 时间戳（完整时间）
4.DATE(datetime) 返回日期部分
5.DATE_ADD(date2,INTERVAL 日期或时间) 在date2上加日期或时间
6.DATE_SUB(date2,INTERVAL 时间) 在date2上减时间
7.DATEDIFF(date1,date2)  两个日期差
8.TIMEDIFF(date1,date2)  两个时间差
9.NOW()  当前时间戳  
10.YEAR|MONTH|DAY(datetime)
11.UNIX_TIMESTAMP()  1970-1-1到现在的秒数
12.FROM_UNIXTIME()  把UNIX_TIMESTAMP秒数转换成指定格式
```
###加密函数
```mysql
1.USER() 查询登录的用户@IP地址
2.DATABASE() 查询当前使用数据库名称
3.MD5(str)  为字符串算出一个MD5的字符串（加密后都是32位），用来加密
4.PASSWORD(str) 加密 authentication_string()
```
###流程控制函数
```mysql
1.IF(expr1,expr2,expr3) 1真返2否返3
2.IFNULL(expr1,pxpr2) 1不空返回1，否则返回2
3.SELECT CASE WHEN expr1 THEN expr2 WHEN expr3 THEN expr4 ELSE expr5 END;
     1真饭返2，否则看下一个分支……
```

****
##多表
###查询
```mysql
单表查询增强
1.MySQL中日期可以直接比较
2.LIKE(模糊查询)：   % 0到多个任意字符
                   _ 单个任意字符
3.ORDER BY ： ASC DESC
分页查询
1.LIMIT：      一页一页写
分组增强
1.GROUP BY：  
2.COUNT：不统计null！！！
3.DISTINCT
1.GROUP BY-HAVING-ORDER BY-LIMIT
```
多表查询本质：先写出笛卡尔集，由简到难
子查询本质：从内到外
```mysql
多表笛卡尔集
1.员工表emp、部门表dept
2.若不加条件返回结果为笛卡尔集！！！SELECT * FROM emp,dept;
3.用WHERE加条件
4.!!!多表查询的条件不能少于表的个数-1，否则会出现笛卡尔集！！！
5.记得BETWEEN(先写出笛卡尔集，由简到难)

自连接
1.上级下级都在ename列，编号在empno列，上级列在mgr。
2.一张表当两张表用！

子查询（嵌入其他sql语句的SELECT语句）
1.单行子查询：返回一行
2.多行子查询：返回多行 用  IN(相当于for遍历)
3.子查询当作临时表（嵌入的位置多样）
4.ALL和ANY
5.多列子查询   temp.*
```
***
###表复制
```mysql
1. INSERT INTO 和 SELECT 
2.删除一张表中的重复记录(去重DISTINCT)(创建临时表)
```
###合并查询
```mysql
1.UNION ALL(不去重)
2.UNION(去重)
```

****
##外连接
###（左右本质一样）
```mysql
把左侧/右侧没有与另一张表关联的数据也一同全部显示出来
1.左外连接 LEFT JOIN    ON(左表没匹配到的SELECT的左表值也会显示)
2.右外连接 RIGHT JOIN   ON (右表没匹配到的SELECT的右表值也会显示)
```
***
```mysql
主键
1.直接在字段名后指定：字段名 PRIMARY KEY
2.在表定义最后写：PRIMARY KEY(列名)

UNIQUE
1.定义了UNIQUE的列不能重复
2.如果定义了UNIQUE的列没有定义NOT NULL 则该列可以有多个NULL
3.一张表可以有多个UNIQUE列

外键约束（理解建立外键约束！只要新添加一行数据就会建立外键约束（aa和bb））
1.注意约束（a表的aa列是外键（b表的主键bb），则aa列不能添加bb列没有的值）
3.若bb没有定义NOT NULL(即外键允许为空) 则可以在a中添加aa列为NULL！！！！！
2.FOREIGN KEY (class_id) REFERENCRS my_class(id);

CHECK
1.强制行数据满足给定的条件
2.sex VARCHAR(6) CHECK (sex IN('man' , 'woman'))
3.sal DOUBLE CHECK (sal > 1000 AND sal <2000)

AUTO_INCREMENT
1.从1开始自增长1、2、3……
2.sex VARCHAR(6) PRIMATR KEY AUTO_INCREMENT = 100 修改默认的初始值
3.若给定了一个值，就按给定值输出，并从给定值开始增长（优先级）
```
***
##索引
```mysql
1.没有索引时是做全表扫描(不管是否找到)
2.为一个字段创建索引会创建一个该索引的二叉树(中间值为根节点)
3.(增删改会变慢)(查变快)
1.主键自动为索引(类型: PRIMARY KEY)
2.唯一索引(UNIQUE)
3.普通索引(INDEX)
4.全文索引(FULLTEXT) 一般全文索引用Solr和ElasticSearch(ES)

1.索引的增删改查
1.创建索引规则：
      1.1:较频繁作为查询字段(不会出现在WHERE中的字段不建议创建索引)
      1.2:唯一性太差不建议单独创建索引
      1.3:更新频繁不建议创建索引(会频繁维护二叉树)
```
***
##事务
```mysql
加锁(神奇)

加锁后A事务修改后未提交，
B事务  SELECT * FROM emp; 回车执行不了，
等A事务COMMIT后，
B事务之前的回车执行成功
```
```mysql
基础:
1.由一组DML语句组成,要么全部成功,要么全部失败
1.创建表、开始事务(默认设置保存点)、进行DML语句并设置保存点、回退、提交
2.提交事务后不可以回退

1.不开启事务就自动提交DML语句
2.表的InnoDB存储引擎支持事务, MyISAM不支持
3.开启事务: SET autocommit = off 



隔离级别:(事务与事务直接的隔离程度)
1.多个连接开启各自事务操作数据库数据时,数据库负责隔离操作来确保各个连接获取数据的准确性
2.AA脏读: 一个A事务读取另一个事务未提交的修改时,A产生脏读
3.BB不可重复读: 在一个A事务中看到另一个事务提交的修改或者删除操作,A发生不可重复读
4.CC幻读: 在一个A事务中看到另一个事务提交的插入操作,A发生不可重复读
四种隔离级别
1.READ UNCOMMITTED(读未提交): 可能发生AA,BB,CC(不加锁)
2.READ COMMITTED(读已提交): 可能发生BB,CC 不会发生AA(不加锁)
3.REPEATABLE READ(可重复读): 不会发生AA,BB,CC(不加锁)
4.SERIALIZABLE(可串行化): 不会发生AA,BB,CC(加锁(A事务发现另一个事务在操作表时就不会操作该表))


  
1.查看当前会话隔离级别:(在MySQL命令行执行)
      SELECT @@tx_isolation
  查看系统当前隔离级别:
      SELECT @@global.tx_isolation
2.设置当前会话隔离级别:
      SET SESSION TRANSACTION ISOLATION LEVEL READ UNCOMMITTED;
  设置系统当前隔离级别:
      SET GLOBAL TRANSACTION ISOLATION LEVEL
记得开启事务
      STRAT TRANSECTION
      
1.设置默认隔离级别
      在my.ini配置文件中设置:
      transection isolation = READ-UNCOMMITTED
    
    
    
ACID特性
1.原子性: 事务中的操作要么都发生, 要么都不发生
2.一致性: 事务提交后就开启了另一个一致性状态(事务是个整体)
3.隔离性: 多个并发事务之间相互隔离
4.持久性: 提交后就DML写入数据库, 永久改变
```
***
##存储引擎
```mysql
1.查看所有的存储引擎
      SHOW ENGINES
2.innodb
      支持事务 外键 行级锁
3.设置存储引擎
      `name` VARCHAR(20) ENGINE MYISAM
4.添加速度快 不支持外键和事务 支持表级锁
5.ENGINE MAEMORY
      数据存储在内存中(关闭了MySQL服务后, 数据丢失, 表还在)
      执行速度快(没有IO读写)
      支持默认索引(哈希表)
6.MYISAM: 不需要事务, 只是CRUD操作
  innodb: 需要支持事务
  MAEMORY: 速度快,不重要的表(在线状态)
```
***
##视图
```mysql
1.视图是一个虚拟表, 内容由查询定义, 视图包含列, 数据来自真实表(基表)
2.通过视图可以修改基表
3.基表可以有多个



1.创建视图:
      CREATE VIEW emp_view01
            AS 
            SELECT empno,ename,job,depto FROM emp;
2.查看视图:
      DESC emp_view01;
      SELECT * FROM emp_view01;
      SELECT empno,job FROM emp_view01;
3.查看创建视图的指令:
      SHOW CREATE VIEW emp_view01;
4.删除视图:
      DROP VIEW emp_view01;
      
      
细节: 
      1.创建视图后, 只有视图结构文件(.frm), 没有数据结构文件(.ibd)
      2.视图和基表的修改相互影响
      3.视图中可以再生成视图(基表不变)
```
***
##Mysql管理
```mysql
1.创建不同MySQL操作权限的用户
            CREATE USER 'zjr_zkk'@ 'localhost' IDENTIFIED BY '123456'
            'zjr_zkk'@'localhost' 是用户完整信息, 用户名和登录IP
            用户信息存放在'mysql.user'表中，密码是加密后的密码
            SELECT 'host','user',authentication_string
                FROM mysql.user;
2.删除用户
            DROP USER 'zjr_zkk'@ 'localhost';
3.登录

4.修改密码
(自己的密码)  SET PASSWORD  = PASSWORD ('123456789');
(其他用户的密码)  SET PASSWORD FOR 'root'@'localhost' = PASSWORD('11111');



权限管理
1.赋予权限:(不赋予权限只能操作一个默认的系统数据库)
        grant 权限列表 on 库.对象名 to '用户名' @ '登录位置' [identify by '密码']
        权限列表: 多个权限用逗号隔开
                all 即赋予该用户在该对象上的所有权限
        库.对象名: *.*  本系统中所有数据库的所有对象
                  库.*  某个数据库的所有数据对象(表,视图,存储过程……)
        identify by 可以省略
            不省略:   用户存在就修改密码   用户不存在就创建用户
2.回收权限:
        grant--revoke
3.权限生效指令(刷新)  FLUSH PRIVILEGES


细节：
        CREATE USER jack  未指定Host,则为%(表示所有IP都有连接权限)
        CREATE USER 'james' @ '192.168.1.%' ; (表示在一个IP段内可以登录)
        DROP USER jack  (因为删除的默认操作是 DROP USER 'jack' @ '%')(而jack IP就是%)
        DROP USER 'james' @ '192.168.1.%';   (不是%就得明确指出)
```
