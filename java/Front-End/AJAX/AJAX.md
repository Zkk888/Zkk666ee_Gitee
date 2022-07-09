```html
1. 创建XHR对象
2. 设置响应函数
3. 设置要访问的页面
4. 发出请求
5. 当服务端的响应返回，响应函数被调用。
6. 在响应函数中，判断响应是否成功，如果成功获取服务端返回的文本，并显示在span中


创建XHR对象 XMLHttpRequest
XHR对象是一个javascript对象，它可以在用户没有感觉的情况下，就像背后运行的一根小线程一般，悄悄的和服务器进行数据交互
AJAX就是通过它做到无刷新效果的
```
```html
<span>输入账号 :</span>
<input id="name" name="name" onkeyup="check()" type="text"> 
<span id="checkResult"></span>
  
<script>
var xmlhttp;
function check(){
  var name = document.getElementById("name").value;
  var url = "https://how2j.cn/study/checkName.jsp?name="+name;
  
  xmlhttp =new XMLHttpRequest();
  xmlhttp.onreadystatechange=checkResult; //响应函数
  xmlhttp.open("GET",url,true);   //设置访问的页面
  xmlhttp.send(null);  //执行访问
}
  
function checkResult(){
  if (xmlhttp.readyState==4 && xmlhttp.status==200)
    document.getElementById('checkResult').innerHTML=xmlhttp.responseText;
   
}
  
</script>
```
```html
<span>输入账号 :</span>
<input id="name" name="name" onkeyup="check()" type="text"> 
<span id="checkResult"></span>
   
<script>
var xmlhttp;
function check(){
  var name = document.getElementById("name").value;
  var url = "https://how2j.cn/study/checkName.jsp?";
   
  xmlhttp =new XMLHttpRequest();
  xmlhttp.onreadystatechange=checkResult; //响应函数
  xmlhttp.open("POST",url,true);   //设置访问的页面
  xmlhttp.send(new String("name="+name).toString());  //执行访问
}
   
function checkResult(){
  if (xmlhttp.readyState==4 && xmlhttp.status==200)
    document.getElementById('checkResult').innerHTML=xmlhttp.responseText;
    
}
   
</script>
```
***
```html
1.创建XMLHttpRequest对象
除了IE5和IE6，现代其他的浏览器都内建了XMLHttpRequest对象，
可以通过if(window.XMLHttpRequest)是否为真来判断。
if(window.XMLHttpRequest) var xmlhttp= new  XMLHttpRequest();

2.设置响应函数
语法为：xmlhttp.onreadystatechange=checkResult;
onreadystatechange属性，定义当readystate属性变化时调用的函数，
readystate属性，定义保存XMLHttpRequest的状态：
0：请求未初始化；
1：服务器连接已建立；
2：请求已收到；
3：正在处理请求
4：请求已完成且响应已就绪。
checkResult为响应函数名。

3.设置如何访问页面
语法为：xmlhttp.open(method,url,async);
method：请求类型 GET 或 POST
url：文件在服务器上的位置
async：true（异步）或 false（同步）

method大部分情况都能用GET，在下面情况使用POST
1）无法使用缓存文件（更新服务器上的文件或数据库）
2）向服务器发送大量数据（POST 没有数据量限制）
3）发送包含未知字符的用户输入时，POST 比 GET 更稳定也更可靠

url在使用GET时，如果希望向服务器发送信息，可以在url后面加上信息参数，
例如url = "https://how2j.cn/study/checkName.jsp?name=gareen";

async的值必须设置为true，如果XMLHttpRequest对象要用于AJAX的话。

4.执行访问：xmlhttp.send(string);
当使用GET时，string为空；
而当使用POST时，当需要向服务器发送信息，
string就为信息参数，而不是添加在url上，
类似xmlhttp.send(“name=gareen”)；

5.处理服务器的响应信息，响应函数的具体实现
function checkResult(){
  if (xmlhttp.readyState==4 && xmlhttp.status==200)
    document.getElementById('checkResult').innerHTML=xmlhttp.responseText;}
xmlhttp.readyState==4为真，说明浏览器请求已完成且响应已就绪。

status属性，保存服务器响应信息的状态号
200：“OK”，响应正常；
403：“Forbidden”,禁止访问；
404：“Not Found”,没有找到；
responseText，获得字符串形式的响应数据，即JSON数据格式。

```