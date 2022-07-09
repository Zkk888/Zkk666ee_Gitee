###批量导入txt数据
```mysql
    LOAD DATA INFILE '\ChengDu.txt'
    IGNORE INTO TABLE `data`
    FIELDS TERMINATED BY ','
    LINES TERMINATED BY '\n'
```