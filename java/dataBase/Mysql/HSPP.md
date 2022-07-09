```mysql
mysql -u root -p
exit
```
##数据库的查看、删除、备份、恢复
```mysql
CREATE DATABASE zkk666
USE zkk666
DROP DATABASE zkk666
CREATE DATABASE zkk666 CHARACTER SET utf8
CREATE DATABASE zkk666 CHARACTER SET utf8 COLLATE utf8_bin
```
```mysql
SHOW DATABASES
SHOW TABLES 
SHOW CREATE DATABASE zkk666(显示数据库创建语句)
DROP DATABASE [IF EXIST] zkk666
```
```mysql
mysqldump -u root -p -B zkk666 > d:\\bak.sql(bak.sql存放备份文件即sql语句)
source d:\\bak.sql(在MySQL命令行下执行)
musqldump -u root -p 数据库 表1 >d:\\bakk.sql(-B即时备份数据库)
```
##表的创建、删除、修改
```mysql
INSERT INTO user(id, name, birthday) VALUES ('1','张广发','2002-01-11');
SELECT id FROM user WHERE birthday = '2002-01-11';
DROP TABLE student;
```
```mysql
CREATE TABLE student (
                         no VARCHAR(20) PRIMARY KEY,
                         name VARCHAR(255) NOT NULL,
                         sex VARCHAR(10) NOT NULL,
                         birthday DATE, 
                         class VARCHAR(20) 
);
CREATE TABLE `user` (
        `id` INT NOT NULL PRIMARY KEY ,
        `name` VARCHAR(255) NOT NULL DEFAULT '',
        `birthday` DATE NOT NULL ,
        `login_time` TIMESTAMP  NOT NULL DEFAULT CURRENT_TIMESTAMP
                ON UPDATE CURRENT_TIMESTAMP,
        FOREIGN KEY(name) REFERENCES student(name)
                    )
                    
        CHARACTER SET utf8 COLLATE utf8_bin ENGINE INNODB;

______________________________________________________________________
*        ***操作对象是列属性（不是数据）****
ALTER TABLE user ADD sex VARCHAR(10) NOT NULL DEFAULT '' AFTER name;
ALTER TABLE user MODIFY name VARCHAR(20) NOT NULL DEFAULT '';
ALTER TABLE user DROP birthday;
ALTER TABLE user CHANGE 'id' 'user_id' VARCHAR(20) NOT NULL DEFAULT '';
*        ***操作对象是列属性（不是数据）****
_____________________________________________________________________
*        (CRUD)***操作对象是数据****(CRUD)
INSERT INTO user(id, name, birthday) VALUES (1,'张广发','2002-01-11'),(2,'金广发','2001-01-11');
UPDATE user SET birthday = '' WHERE name = '张广发'; (置空)
DELETE FROM user WHERE name = '张广发';
SELECT id FROM user WHERE birthday = '2002-01-11';
SELECT DISTINCT id FROM user WHERE birthday = '2002-01-11';
SELECT `name` AS '名字',(chinese+english+math+10) AS total_score FROM student;
SELECT * FROM student WHERE (chinese+english+math) > 200 AND math<chinese AND `student.name` LIKE '韩%';
SELECT * FROM student WHERE english BETWEEN 80 AND 90;(闭区间)
SELECT * FROM student WHERE math IN (89,90,91) = WHERE math = 89 OR math = 90 OR math = 91;
SELECT `student.name`,(chinese+english+math) AS total_score FROM student WHERE student.name LIKE '张%' ORDER BY total_score DESC ;
*        (CRUD)***操作对象是数据****(CRUD)
_____________________________________________________________________
RENAME TABLE user TO zkk;
ALTER TABLE zkk character set utf8;
```
****
##函数
###统计函数
```mysql
SELECT COUNT(*) FROM student;
SELECT COUNT(`name`) FROM student;(非null)
SELECT SUM(math) AS math_total_score,SUM(chinese),SUM(english) FROM student;
SELECT SUM(chinese)/count(*) FROM student;
SELECT AVG(math+chinese) FROM student;
SELECT MAX(chinese+english+math) AS class_highest_score,MIN(chinese+english+math) FROM student;
SELECT AVG(sal),MIN(sal),deptno,job FROM student GROUP BY deptno, job;
SELECT AVG(sal) AS avg_sal,deptno FROM student GROUP BY deptno HAVING avg_sal < 2000;
```
###字符串函数
```mysql
SELECT CHARSET(enmae) FROM emp;
SELECT CONCAT(ename,'job is',job) FROM emp;
SELECT INSTR('zhangjinrong','rong') FROM dual;(DUAL为亚元表，测试表)
SELECT LCASE(ename) FROM emp;SELECT UCASE(ename) FROM emp;
SELECT LEFT(ename,2) FROM emp;
SELECT LENGTH('张金荣') FROM emp;
SELECT ename,REPLACE(job,'MANAGER','经理') FROM emp;
SELECT STRCMP('ZJR','JJJ') FROM emp;
SELECT SUBSTRING(ename, 1, 2) FROM emp;
SELECT LTRIM('   张广发') FROM emp;
```
###数学函数
```mysql
SELECT ABS(-10) FROM dual;
SELECT BIN(10) FROM dual;
SELECT CEILING(-1.1) FROM dual;
SELECT FLOOR(1.1) FROM dual;
SELECT CONV(8,10,2) FROM dual;
SELECT FORMAT(AVG(sal),2),MAX(sal) FROM deptno;
SELECT LEAST(0,1,-10) FROM dual;
SELECT  MOD(10,3) FROM dual;
SELECT RAND() FROM  dual;
SELECT RAND(3) FROM dual;
```
###日期函数
```mysql
SELECT CURRENT_DATE FROM dual;
SELECT CURRENT_TIME FROM dual;
SELECT CURRENT_TIMESTAMP FROM dual;
SELECT NOW() FROM dual;
SELECT DATE(send_time) FROM dual;
SELECT * FROM mes WHERE DATE_ADD(send_time,INTERVAL 10 MINUTE ) >= NOW();
SELECT DATEDIFF('2011-11-11','1990-01-11') FROM dual;
SELECT * FROM mes WHERE send_time >= DATE_SUB(NOW(),INTERVAL 10 MINUTE );
SELECT UNIX_TIMESTAMP() FROM dual;
SELECT FROM_UNIXTIME(13423554,'%Y-%m-%d %H:%i:%s') FROM dual;(注意大小写)
```
###加密函数
```mysql
SELECT USER();
SELECT DATABASE();
SELECT LENGTH(MD5('ZJR')) FROM dual;
SELECT PASSWORD('ZJR') FROM dual;  authentication_string()
```
###流程控制函数
```mysql
SELECT ename , IF(comm IS NULL,0.0,comm) FROM emp;(注意不能用= ， 用 is)
SELECT ename , IFNULL(comm,0.0) FROM emp;
SELECT ename, (SELECT CASE
                WHEN job = 'CLERK' THEN '职员'
                WHEN job = 'MANAGER' THEN '经理'
                ELSE job END) AS 'job' 
            FROM emp;
```
***
##多表
###查询
```mysql
单表查询增强
SELECT * FROM emp WHERE hiredate > '1992-01-11'; (注意格式，hiredate是列属性放的是时间)
SELECT ename,sal FROM emp WHERE name LIKE 'S%';
SELECT ename ,sal FROM emp WHERE name LIKE '__O%';(两个下划线)
SELECT * FROM emp WHERE mgr IS NULL ;(用的是 is ！！！)
SELECT * FROM emp ORDER BY deptno ASC , sal DESC;(先！升序（分组）后！降序)(联系分组)
分页查询
SELECT * FROM emp ORDER BY empno LIMIT 每页显示记录数 * （第几页—1）， 每页显示记录数
分组增强
SELECT COUNT(*), COUNT(IF(comm IS NULL ,1,NULL)) FROM emp;
等价于：SELECT COUNT(*) - COUNT(comm) FROM emp;
SELECT COUNT(DISTINCT mgr) FROM emp;
SELECT deptno,AVG(sal) AS avg_sal
            FROM emp
            GROUP BY deptno
            HAVING avg_sal > 1000
            ORDER BY avg_sal
            LIMIT 0,2;

```
多表查询本质：先写出笛卡尔集，由简到难
子查询本质：从内到外
```mysql
多表
SELECT ename,sal,dname FROM emp,dept WHERE emp.deptno = dept.deptno;
SELECT ename,sal,grade FROM emp,salgrade WHERE sal BETWEEN losal AND hisal;

自连接
SELECT worker.ename AS '职员名' , boss.ename AS '上级名'
            FROM emp worker , emp boss 
            WHERE worker.mgr = boss.empno;

子查询（嵌入其他sql语句的SELECT语句）
（嵌入的位置多样）
SELECT *
        FROM emp
        WHERE deptno = (
            SELECT deptno
            FROM emp
            WHERE eanme = 'SMITH'
            );
<> 是mysql中的 !=
SELECT enmae,job,sal,deptno
        FROM emp
        WHERE job IN (
                SELECT DISTINCT job
                FROM emp
                WHERE deptno = 10
            ) AND deptno <> 10;

把子查询当作临时表
SELECT goods_id,ecs_gooods.cat_id,goods_name,shop_price
        FROM (
                SELECT cat_id,MAX(shop_price) AS max_price
                FROM ecs_goods
                GROUP BY cat_id
                 ) temp , ecs_goods
        WHERE temp.cat_id = ecs_goods.cat_id
        AND temp.max_price = ecs_goods.shop_price

ALL和ANY
SELECT ename FROM emp WHERE sal > ANY (     SELECT ename FROM emp WHERE sal >  (
                    SELECT sal FROM emp     SELECT MIN(sal) FROM emp
                    WHERE DEPTNO = 10       WHERE DEPTNO = 10
)                                           )

多列子查询
SELECT * FROM emp
        WHERE (deptno , job) = (           (注意对应顺序)
                    SELECT deptno , job
                    FROM emp
                    WHERE ename = 'ALLEN'
            ) AND ename != 'ALLEN'
```
###表复制
```mysql
INSERT INTO table1 (a,b,c,d)
            SELECT aa,bb,cc,dd FROM emp;
自我复制
INSERT INTO table1 SELECT * FROM emp;
```
###合并查询
```mysql
CREATE TABLE table1 LIKE emp;
INSERT INTO table1 SELECT * FROM emp;
```

****
##外连接
```mysql
把左侧/右侧没有与另一张表关联的数据也一同全部显示出来
SELECT `name`,stu.id,grade 
                FROM stu LEFT JOIN exam ON stu.id = exam.id;
                (stu没匹配到SELECT的stu值也会显示)
SELECT `name`,stu.id,grade
                FROM stu LEFT JOIN exam ON stu.id = exam.id;
                (exam没匹配到SELECT的exam值也会显示)
```
***
##索引
```mysql
1.添加唯一索引：(某列不重复优先考虑)
            CREATE UNIQUE INDEX id_index ON emp(id);
2.添加普通索引：
            CREATE INDEX id_index ON emp(id);
            ALTER TABLE emp ADD INDEX id_index(id);
3.添加主键索引：(添加主键即可)
            id INT PRIMARY KEY,
            ALTER TABLE emp ADD PRIMARY KEY (id);
1.删除索引：
            DROP INDEX id_index ON emp;
2.删除主键索引：
            ALTER TABLE emp DROP PRIMARY KEY ;
1.修改索引(先删再加)
2.查询索引：
            SHOW INDEX FROM emp;
            SHOW INDEXES FROM emp;
            SHOW KEYS FROM emp;
            DESC emp;
```
***
##事务
```mysql
    START TRANSACTION(SET autocommit = off ) ;
    SAVEPOINT a;
    INSERT INTO emp VALUES (100,'jack');
    SAVEPOINT b
    INSERT INTO emp VALUES (200,'bob');
    ROLLBACK TO b;
    ROLLBACK TO a;
    ROLLBACK ;(直接回退到事务开始状态)
    COMMIT ;(提交事务，删除保存到，不能回退)
```