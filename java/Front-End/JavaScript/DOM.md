##DOM 是Document Object Model( 文档对象模型 )的缩写。
```html
1.节点概念：DOM把所有的html都转换为节点
                    整个文档 是一个节点
                    元素 是节点
                    元素属性 是节点
                    元素内容 是节点
                    注释 也是节点
                <script>
                    function p(s){
                        document.write(s);
                        document.write("<br>");
                    }   
                    var  div1 = document.getElementById("d1");
                    p("文档节点"+document);
                    p("元素"+div1);
                    p("属性节点"+div1.attributes[0]);
                    p("内容节点"+div1.childNodes[0]);
                </script>
2.获取节点：  通过id获取元素节点：  var  div1 = document.getElementById("d1");
                            document.write(div1);
            通过标签名称获取元素节点：   <html>
                                <div >hello javascript</div>
                                <div >hello BOM</div>
                                <div >hello DOM</div>
                                <br>
                                <script>
                                    var  divs = document.getElementsByTagName("div");
                                    for(i=0;i<divs.length;i++){
                                        document.write(divs[i]); -----数组的形式
                                        document.write("<br>");
                                        }
                                </script>
                                </html>
            通过类名获取元素节点：  var  elements= document.getElementsByClassName("d");
                                多个有class标签的<d>,for循环write
            通过表单元素的name获取元素节点：var  elements= document.getElementsByName("userName");
  （注意顺序）获取不到?  因为javascript是解释语言，是顺序执行的。 在执行到 document.getElementById的时候，div标签还没有加载，所以无法获取。
        获取属性节点： 首先通过getElementById获取元素节点，然后通过元素节点的attributes获取其下所有的属性节点。
                    属性节点是多个，所以是以数组的形式返回出来的，接着通过for循环遍历，查看每个节点的nodeName和nodeValue
                    风格：as表示所有的属性，as["id"]取出名称是id的属性
        获取内容节点： 首先通过document.getElementById获取元素节点，然后通过childNodes获取其所有的子节点。 其中第一个子节点，就是其内容节点。
                    然后借助nodeName和nodeValue把内容节点的名称和值打印出来。
3.节点的属性：节点名称：------nodeName表示一个节点的名字
                var  div1 = document.getElementById("d1");
                    document.nodeName 文档的节点名，是 固定的--------#document
                    div1.nodeName 元素的节点名，是对应的标签名 --------div
                    div1.attributes[0].nodeName 属性的节点名，是对应的属性名----- id
                    div1.childNodes[0].nodeName 内容的节点名，是固定的------ #text
            节点值：------nodeValue表示一个节点的值
                    document.nodeValue 文档的节点值，是 null
                    div1.nodeValue 元素的节点值，是null
                    div1.attributes[0].nodeValue 属性的节点值，是对应的属性值 d1
                    div1.childNodes[0].nodeValue 内容的节点值，是内容 即： #text
            节点类型：-----nodeType表示一个节点的类型
                    document的nodeType是：9
                    元素节点的nodeType是：1
                    属性节点的nodeType是：2
                    内容节点的nodeType是：3
                    注释的nodeType是：8
            元素的文本内容：   document.getElementById("d1").childNodes[0].nodeValue= "通过childNode[0].value改变内容";
                            document.getElementById("d1").innerHTML= "通过innerHTML改变内容";
            元素上的属性：test = input1.getAttribute("test")
                        test = input1.attributes["test"].nodeValue
4.样式： 隐藏和显示：   var d = document.getElementById("d");
                    d.style.display="none"/"block";
        改变背景色：  var d1 = document.getElementById("d1");
    （用Jquery写css）d1.style.backgroundColor="green";
```
```html
5.事件：焦点事件：焦点相关的事件，分别有获取焦点和失去焦点
（人机交互！动作！）   当组件获取焦点的时候，会触发onfocus事件
                   当组件失去焦点的时候，会触发onblur事件
                    <input type="text" onfocus="f()" onblur="b()" id="input1" placeHolder="输入框1" >
                    document.getElementById("message").innerHTML="输入框1获取了焦点";
                    document.getElementById("message").innerHTML="输入框1丢失了焦点";
        鼠标事件：由鼠标按下，鼠标弹起，鼠标经过，鼠标进入，鼠标退出几个事件组成
                    当在组件上鼠标按下的时候，会触发onmousedown事件
                    当在组件上鼠标弹起的时候，会触发onmouseup事件
                    当在组件上鼠标经过的时候，会触发onmousemove事件
                    当在组件上鼠标进入的时候，会触发onmouseover事件
                    当在组件上鼠标退出的时候，会触发onmouseout事件
        键盘事件：当在组件上键盘按下的时候，会触发onkeydown事件
                当在组件上键盘按下的时候，也会触发onkeypress事件
                当在组件上键盘弹起的时候，会触发onkeyup事件
                    var text = "按下了键" + e.keyCode;
                    if(e.shiftKey==1)
                    text += " 并且按下了shift键";
                    document.getElementById("message").innerHTML=text ;
        点击事件：当在组件上单击的时候，会触发onclick事件
                当在组件上双击的时候，会触发ondblclick事件
        变化事件：当组件的值发生变化的时候，会触发onchange事件
                注：对于输入框而言，只有在失去焦点的时候，才会触发onchange
        提交事件：可以在form元素上，监听提交事件
                当form元素@提交的时候，会触发onsubmit事件
        加载事件：当整个文档加载成功，或者一个图片加载成功，会触发加载事件
                当body元素或者img@加载的时候，会触发onload事件
        当前事件：this表示触发事件的组件，可以在调用函数的时候，作为参数传进去
<input type="button" onclick="singleClick(this)" value="演示this的按钮1" >
<input type="button" onclick="singleClick(this)" value="演示this的按钮2" >
        阻止事件的发生：   在调用函数的时候，增加一个return
                        在函数中，如果发现用户名为空，则返回false
                        当onSubmit得到的返回值是false的时候，表单的提交功能就被取消了
                                <form method="post" action="/study/login.jsp" onsubmit="return login()">
```
***
```html
6.节点关系
        1.  parentNode、firstNode、lastNode、previousSibling、nextSibling、children
        2.  node = document.getElementById("d1");--通过朋辈节点
            node.parentNode
        3.  d2.previousSibling.innerHTML--通过朋辈节点
            d2.nextSibling.nodeName
        4.  var div = document.getElementById("parentDiv");  ---通过父节点获取Child
            div.firstChild.nodeName、div.lastChild.nodeName、div.childNodes.length
        5.  childNodes 会包含文本节点
            children 会排除文本节点
        6.  firstChild 如果父节点的开始标签和第一个元素的开始标签之间有文本、空格、换行，
            那么firstChild第一个子节点将会是文本节点，不会是第一个元素节点
            标签之间有任何字符、空白、换行都会产生文本元素。 所以获取到的节点是#text
7.创建节点
        创建元素节点： var hr=document.createElement("hr");
                    var div1 = document.getElementById("d");
                    div1.appendChild(hr);
        创建文本节点： var p=document.createElement("p");
                    var text = document.createTextNode("这是通过DOM创建出来的<p>");
                    p.appendChild(text);
        创建属性节点： var a=document.createElement("a");
                    var content = document.createTextNode("http://12306.com");
                    a.appendChild(content);  //创建元素节点添加文本节点
                    var href = document.createAttribute("href");
                    href.nodeValue="http://12306.com";
                    a.setAttributeNode(href); //元素节点设置属性节点
                    var div1 = document.getElementById("d");
                    div1.appendChild(a);  
8.删除节点：
        删除元素节点： var parentDiv = document.getElementById("parentDiv");
                    var div2= document.getElementById("div2");
                    parentDiv.removeChild(div2);
        删除属性节点： var link= document.getElementById("link");
                    link.removeAttribute("href");
        删除文本节点： 1.  childNodes[0] 获取文本节点
                        children[0] 只能获取第一个子元素节点，不能获取文本节点
                                var parentDiv = document.getElementById("parentDiv");
                                var textNode = parentDiv.childNodes[0];
                    2.  通过removeChild删除该文本节点
                        但是这种方式比较麻烦，一般都是直接通过innerHTML设置为空即可。注: 通过innerHTML=""的方式，同样会导致文本子节点被删除。
                                var parentDiv = document.getElementById("parentDiv");
                                parentDiv.innerHTML="";
9.      替换节点： parentDiv.replaceChild(d4,d3);  第一个参数是保留的节点，第二个参数是被替换的节点
10.     插入节点：parentDiv.appendChild(d4);
                        通过appendChild追加节点。 追加节点一定是把新的节点插在最后面
                parentDiv.insertBefore(d25,d3);  第一个参数是新元素，第二个参数是插入位置
                        需要在指定位置插入节点，而不是只是追加在后面。
```