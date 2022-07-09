##概念
```html
1.标签：标签由开始标签和结束标签组成
2.元素：元素指的是从开始标签到结束标签之间所有的代码
3.属性用来修饰标签的
4.html使用<!-- --> 进行注释
```
***
##基本标签
```html
1.粗体：b  是bold的缩写，仅仅表示该文本是粗体的，并不暗示这段文字的重要性
        strong  虽然也是粗体，但是更多的是强调语义上的加重，提醒用户该文本的重要性。
2.斜体：i  是italic的缩写，仅仅表示该文本是斜体的，并不暗示这段文字的重要性
       em  是 Emphasized的缩写，虽然也是斜体，但是更多的是强调语义上的加重，提醒用户该文本的重要性
3.预格式：pre  需要在网页上显示代码，比如java代码
4.删除效果：del 和 s(不建议用)
5.下划线：ins 和 u(不建议用)
6.图像：<img width="200" height="200" src="https://how2j.cn/example.gif"/>
       图片在上级目录，则在src上加上 ../  即可访问上级目录的图片
       如果是在上级目录的上级目录，则使用 ../../
       src使用图片所在的绝对路径，并在前面加上file://
   alt属性:当图片存在的时候，alt是不会显示的;当图片不存在的时候，alt就会出现
        <img width=? height=? src=? alt=?/>
7.超链接：<a href="http://www.12306.com">12306</a>
        在新的页面打开超链
        <a href="http://www.12306.cn" target="_blank">http://www.12306.cn</a>
        超链上的提示文字
        title="跳转到http://www.12306.com"
        使用图片作为超链：
        <a href="http://www.12306.com">
        <img src="https://how2j.cn/example.gif"/>
        </a>
8.表格： <table>标签用于显示一个表格
        <tr> 表示行 (table row)
        <td> 表示列又叫单元格 (table data)
        边框：属性border="1"
        table宽度：属性 width="200px"
        单元格td宽度绝对值：属性 width="50px"单元格宽度相对值：width="80%"
        单元格水平对齐：属性align="left" "center" "right"
        单元格垂直对齐：属性valign="top" "middle" "bottom"
        单元格横跨两列, 水平合并：属性colspan="n"  合并n列
        单元格横跨两行, 垂直合并：属性rowspan="m" 合并m行
        背景色：设置tr或者td的属性bgcolor
9.列表：li标签实例化列表
       无序列表：<ul>标签
       有序列表：<ol>标签
10.块：<div> 和 <span>两种标签都是布局用的，这种标签本身没有任何显示效果，通常是用来结合css进行页面布局
        div是块元素，即自动换行---常见的块元素还有h1,table,p
        span是内联元素，即不会换行---常见的内联元素还有img,a,b,strong
11.字体：标签font常用的属性有 color和size, 分别表示颜色和大小
        颜色通常使用两种方式来表示：颜色名和颜色对应的16进制
12.内敛框架：标签<iframe> 即内联框架，通过内联框架 可以实现在网页中“插入”网页
```
****
##表单元素
```html
1.文本框：<input type="text">  只能够输入一行
         属性size  设置文本框的长度
         属性value  设置初始值
         属性placeholder  设置有背景文字的文本框
2.密码框：<input type="password">
3.表单：<form>用于向服务器提交数据，比如账号密码
            <form action="https://how2j.cn/study/login.jsp">
            账号：<input type="text" name="name"> <br/>
            密码：<input type="password" name="password" > <br/>
            <input type="submit" value="登陆">
            </form>
  (1)使用method="get" 提交数据 是常用的提交数据的方式
     如果form元素没有提供method属性，默认就是get方式提交数据
     get方式的一个特点就是，可以在浏览器的地址栏看到提交的参数，即便是密码也看得到
  (2)使用method="post" 也可以提交数据
     post不会在地址栏显示提交的参数
     如果要提交二进制数据，比如上传文件，必须采用post方式  
  (3)get和post的区别
     get
        是form默认的提交方式
        如果通过一个超链访问某个地址，是get方式
        如果在地址栏直接输入某个地址，是get方式
        提交数据会在浏览器显示出来
        不可以用于提交二进制数据，比如上传文件
     post
        必须在form上通过 method="post" 显示指定
        提交数据不会在浏览器显示出来
        可以用于提交二进制数据，比如上传文件
4.单选框：两个单选，都可以同时选中。 为了达到，同一时间，只能选中其一的效果，需要使用分组
        单选1 <input type="radio" >
        默认选中  checked="checked"
    分组：多个单选框，都在一个分组里，同一时间，只能选中一个单选框
        设置name属性相同即可
        东京热<input type="radio" checked="checked"  name="activity" value="tokyohot" > <br/>
        value是表单用来提交数据的，在后面页面处理时，要获取前面页面提交过来的内容，用的是request name属性，得到的值就是他的value
5.复选框：<input type="checkbox">
        东京热<input type="checkbox" checked="checked"  name="activity" value="tokyohot" > <br/>
6.下拉列表：<select> 即下拉列表
          需要配合<option>使用
          属性size：设置高度（下拉列表框的高度）
          属性multiple：设置多选
          对option元素设置selected="selected" 属性：默认选中
7.文本域：<textarea> 即文本域
         与文本框不同的是，文本域可以有多行，并且可以有滚动条
          属性：cols 和 rows 设置宽度和行数
8.普通按钮：<input type="button"> 即普通按钮
          <input type="button" value="一个按钮">
          普通按钮不具备提交form的效果
9.提交按钮：<input type="submit" value="登陆">
10.重置按钮：<input type="reset" value="重置">
11.图像提交：<input type="image" src="https://how2j.cn/example.gif">
12.按钮标签：<button></button>即按钮标签
           与<input type="button">不同的是，<button>标签功能更为丰富
           文字按钮：<button>按钮</button>
           图片按钮：<button><img src="https://how2j.cn/example.gif"/></button>
           数据提交：<button type="submit">登陆</button>
```