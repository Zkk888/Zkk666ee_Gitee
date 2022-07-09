##语言基础
###script
```html
document是javascript的内置对象，代表浏览器的文档部分
document.write("Hello Javascript"); 向文档写入字符串
```
```html
1.script标签：javascript代码必须放在script标签中
             script标签可以放在html的任何地方，一般建议放在head标签里
             使用外部js文件：<html>
                          <script src="https://how2j.cn/study/hello.js"></script>
                          </html>   
2.变量：使用var声明一个变量 <script>
   (关键字var 可有可无var) x = 10;
                        document.write("变量x的值:"+x); 
                        </script>
       变量命名：开头可以用 _$和字母
               其他部分可以用 $ _ 字母或者数字
3.基本数据类型：   undefined：变量被声明却没有赋值
(都是用var声明)   Boolean：true和false
                Number：表示十进制，八进制，十六进制整数，浮点数，科学记数法
                        var a=10; //十进制
                        var b=012;//第一位是0，表示八进制
                        var c=0xA;//0x开头表示十六进制
                        var d=3.14;//有小数点表示浮点数  
                        var e=3.14e2;//使用e的幂表示科学计数法
                字符串：没有字符的概念，只有字符串，所以单引号和双引号，都用来表示字符串。
                变量的类型是动态的，当值是整数的时候，就是Number类型，当值是字符串的时候，就是String类型
                typeof:判断数据类型----typeof x
                null表示一个对象不存在
4.类型转换：  伪对象：即便是基本类型，也是伪对象，所以他们都有属性和方法。
            toString()：用于转换为字符串
            Number转换为字符串: 默认模式和基模式---a.toString()---a.toString(2/8/16)
            parseInt("10abc")和parseFloat(): 转换为数字"10abc" 会被转换为 10
            如果完全不包含数字，则返回NaN - Not a Number
            Boolean():  当转换字符串时：非空即为true
                        当转换数字时：非0即为true
                        当转换对象时：非null即为true
            Number()和parseInt()的区别:  当转换的内容包含非数字的时候，Number() 会返回NaN(Not a Number)
                                        parseInt() 要看情况，如果以数字开头，就会返回开头的合法数字部分，如果以非数字开头，则返回NaN
            String()和toString()的区别:  区别在于对null的处理
                                        String()会返回字符串"null"
                                        toString() 就会报错，无法执行
5.函数： function关键字
6.作用域： 参数的作用域、全局变量的作用域(定义在函数前面，即全局变量，所有函数都可以访问)
7.事件：javascript允许html与用户交互的行为。 用户任何对网页的操作，都会产生一个事件。
8.算术运算符：+ 具备多态特征
                当两边都是数字的时候 ，表现为算数运算符
                当任意一边是字符串的时候，表现为字符串连接符
9.逻辑运算符：绝对等，绝对不等于
                1=='1': true
                1==='1': false
10.条件、循环语句；错误处理     try{
                            document.write("试图调用不存在的函数f2()<br>");
                            f2();  //调用不存在的函数f2();
                            }
                            catch(err){
                            document.write("捕捉到错误产生:");
                            document.write(err.message);
                            }
```
***
##对象(一个类型object)
###注意声明一个变量和一个对象
```html
1.Number:   Number是对象Number,和基本数据类型中的基本类型Number是不一样的Number。
            var x = new Number(123);var y = 123;
            数字对象x的值:123
            数字对象x的类型:object
            基本类型y的值:123
            基本类型y的类型:number
        最大值、最小值：Number.MIN_VALUE---Number.MAX_VALUE
        var a = new Number("123abc"); //通过非数字创建Number对象，得到的是一个NaN
            NaN "不等于" Number.NaN----正确判断是否是NaN的方式是调用isNaN函数:'+isNaN(a)
            toFixed(n)--保留n位小数--返回一个数字的小数表达
            toExponential()---返回一个数字的科学计数法表达
                    var a = new Number("123");
                    var b = a.valueOf();
                    p('数字对象a的类型是: '+typeof a); //返回object
                    p('通过valueOf()返回的值的类型是'+typeof b); //返回number
2.字符串：   返回指定位置的字符
            charAt 返回指定位置的字符
            charCodeAt 返回指定位置的字符对应的Unicode码
            字符串拼接：x.concat(y)
            子字符串出现的位置：indexOf 返回子字符串第一次出现的位置
                            lastIndexOf 返回子字符串最后一次出现的位置
            比较两段字符串是否相同：x.localeCompare(y)
            截取一段子字符串：x.substring (0,3)
            通过分隔符把字符串转换为数组：var z =  x.split(" ",2);
            替换子字符串：var y = x.replace("a","o");
            返回基本类型：charAt()、concat()、substring() 返回值类型都是string
3.数组：     创建数组对象：new Array()
            遍历一个数组：for(i in x){}---增强for
            连接数组：concat()
            join()：通过指定分隔符，返回一个数组的字符串表达：z = x.join("@")
            push()  pop()：分别在最后的位置插入数据和获取数据(获取后删除)：
            x.unshift (5);------var e = x.shift ();   分别在最开始的位置插入数据和获取数据(获取后删除)：
            sort：x.sort();
            自定义排序算法：x.sort(comparator);调用sort函数的时候，把这个比较器函数comparator作为参数传递进去即可

4.日期： new Date() 创建一个日期对象---:Mon May 24 2021 14:36:31 GMT+0800 (中国标准时间)
        分别获取年/月/日： d.getFullYear()
                        d.getMonth()+1--getMonth()返回的月数，是基零的，0代表1月份
                        d.getDate()
        分别获取时:分:秒:毫秒： d.getHours()
                            d.getMinutes()
                            d.getSeconds()
                            d.getMilliseconds()
    Date()对象的方法：
                一周的第几天：getDay()   var day=new Date().getDay()今天是本周的第几天。与getMonth()一样，返回值是基0的。
                获取从1970/1/1 08:00:00 至今的毫秒数 var time = new Date().getTime();
        修改日期和时间：d.setFullYear(2012);
                    d.setMonth(11); //月份是基0的，所以11表示12月
                    d.setDate(12);
                    d.setHours(0);
                    d.setMinutes(0);
                    d.setSeconds(0);
5.math： 自然对数和圆周率  Math.E （自然对数）
                        Math.PI （圆周率）
         绝对值 Math.abs(-1)   
        最小最大，求幂：Math.min(1,100)  Math.pow(3,3)
        四舍五入：Math.round(3.4)
        随机数：
                一个 0-1 之间的随机数  Math.random()
                5-10 之间的随机数 Math.round(Math.random() *5)+5
                    Math.round(Math.random() *a)+b--(b,a+b)之间的随机整数
6.自定义对象：在JavaScript中可以自定义对象，添加新的属性，添加新的方法
            <script>
                var hero = new Object();
                hero.name = "盖伦"; //定义一个属性name，并且赋值
                hero.kill = function(){
                    document.write(hero.name + " 正在杀敌" ); //定义一个函数kill
                }
                hero.kill(); //调用函数kill
            </script>
通过new Object创建对象有个问题，就是每创建一个对象，都得重新定义属性和函数。这样代码的重用性不好
那么，采用另一种方式，通过function设计一种对象。 然后实例化它 。
这种思路很像Java里的设计一种类，但是 javascript没有类，只有对象，所以我们叫设计一种对象
            <script>
                function Hero(name){
                    this.name = name;
                    this.kill = function(){
                        document.write(this.name + "正在杀敌<br>");
                    }
                }
                var gareen = new Hero("盖伦");
                gareen.kill();
                var teemo = new Hero("提莫");
                teemo.kill();   
            </script>
            为已经存在的对象，增加新的方法：prototype
            Hero.prototype.keng = function(){
            document.write(this.name + "正在坑队友<br>");
            }
```
***
##BOM
###浏览器对象模型(Browser Object Model)
```html
            一旦页面加载，就会自动创建window对象，所以无需手动创建window对象。
            通过window对象可以获取文档显示区域的高度和宽度
Window(窗口): 获取文档显示区域的高度和宽度：
                window.innerWidth
                window.innerHeight
            获取外部窗体的宽度和高度（所谓的外部窗体即浏览器）
                window.outerWidth
                window.outerHeight
            自动打开一个新的窗口 ： window.open("/")
Navigator(浏览器对象)：
            navigator.appName---浏览器产品名称
            navigator.appVersion---浏览器版本号
            navigator.appCodeName---浏览器内部代码
            navigator.platform---操作系统
            navigator.cookieEnabled---是否启用Cookies
            navigator.userAgent---用户代理报头
Screen对象（用户的屏幕相关信息）：
            screen.width + "*" + screen.height---屏幕分辨率
            screen.availWidth + "*" + screen.availHeight---可用区域大小
History（记录访问历史）：
            返回上一次的访问：history.back()
            返回上上次的访问： history.go(-2); //-1表示上次，-2表示上上次，以次类推
Location（浏览器中的地址栏）：
            刷新当前页面： location.reload();
            跳转到另一个页面： location.assign("/");
            Location的其他属性：
                            协议 location.protocol:https:
                            主机名 location.hostname:how2j.cn
                            端口号 (默认是80，没有即表示80端口)location.port:
                            主机加端口号 location.host: how2j.cn
                            访问的路径 location.pathname: /k/javascript/javascript-bom-location/451.html
                            锚点 location.hash:
                            参数列表 location.search:
弹出框：  警告框：alert("注册成功");
        确认框： var d = confirm("是否要删除");
        输入框：var name = prompt("请输入用户名:");
计时器：  只执行一次<script>
    function printTime(){
        var d = new Date();
        var h= d.getHours();
        var m= d.getMinutes();
        var s= d.getSeconds();
        document.getElementById("time").innerHTML= h+":"+m+":"+s;
    }
    function showTimeIn3Seconds(){
        setTimeout(printTime,3000);
    }
</script>
<div id="time"></div>
<button onclick="showTimeIn3Seconds()">点击后3秒钟后显示当前时间，并且只显示一次</button>
            不停地重复执行：var t = setInterval(printTime,1000);
            终止重复执行： if(s%5==0)--s是秒
                        clearInterval(t);
                            }
不要在setInterval调用的函数中使用document.write();
```