##CSS
###style
```html
div 和 span
：换行与不换行
：固定占用全部大小与根据内容分配大小
```
```html
1.语法：selector {property: value}
       即 选择器{属性:值}
       学习css即学习有哪些选择器，哪些属性以及可以使用什么样的值
    <style>
    p{color:red;}
    </style>
    <p style="color:red">这是style为红色的</p>
2.选择器：元素选择器 通过标签名选择元素
         id选择器  一个元素的id应该是唯一的。另一个元素不应该重复使用
                        <style>
                        p#p1{
                        color:blue;
                        }
                        </style>
                        <p id="p1">id=p1的p</p>
        (id的运用：标签#id值)
         类选择器  <style>  
                  .pre{
                  color:blue;
                  }
                  </style>
                  <p class="pre">前3个</p>
        元素名加class： <style>
                        p.blue{
                        color:blue;
                        }
                        </style>
3.尺寸：p#percentage{
        width:50%;
        height:50%;
        background-color:pink;
        }
4.背景：背景颜色：p.gray {background-color: gray;}
               h1 {background-color: transparent}
        图片做背景：<style>
                  div#test
                  {
                    background-image:url(/study/background.jpg);
                    width:200px;
                    height:100px;
                    }
                    </style>
        背景重复：background-repeat属性   background-repeat: repeat-x;
                值可以选
                repeat; 水平垂直方向都重复
                repeat-x; 只有水平方向重复
                repeat-y; 只有垂直方向重复
                no-repeat; 无重复
        背景平铺：background-size: contain;
5.文本：文字颜色：color:pink
        对齐：<style>
            div#left{
            text-align:left;
            }
            /*让div和span的边框显露出来，便于理解本知识点*/
            div,span{
            border: 1px gray solid;
            margin:10px;
            }
            div#right{
                text-align:right;
            }
            div#center{
                text-align:center;
            }
            span#right{
                text-align:right;
            }
            </style>
        文本修饰：
            <style type="text/css">
                h1 {text-decoration: overline}   上划线
                h2 {text-decoration: line-through}   删除线
                h3 {text-decoration: underline}   下划线
                h4 {text-decoration:blink}  闪烁
                .a {text-decoration: none}  去掉了下划线的超链
            </style>
            <h1>上划线</h1>
            <h2>删除效果</h2>
            <h3>下划线</h3>
            <h4>闪烁效果，大部分浏览器已经取消该效果</h4>
            <a href="https://how2j.cn/">默认的超链</a>
            <a class="a" href="https://how2j.cn/">去掉了下划线的超链</a>
        行间距：        .p{
                       line-height:200%;
                        }
        字符间距：letter-spacing:2;
        单词间距：word-spacing:10;
        首行缩进：text-indent:50; 
        大小写：p.u {text-transform:uppercase}  全部大写
               p.c {text-transform:capitalize}  首字母大写
               p.l {text-transform:lowercase}  全部小写
        空白格：属性：white-space
              值：
                normal 默认。多个空白格或者换行符会被合并成一个空白格
                pre 有多少空白格，显示多少空白格，相当于pre标签,如果长度超出父容器也不会换行。
                pre-wrap 有多少空白格，显示多少空白格，相当于pre标签,如果长度超出父容器，会换行。
                nowrap 一直不换行，直到使用br
6.字体   尺寸：font-size:30px;
             0.5em 等同于 50%比例的文字
        风格：font-style:
             normal 标准字体
             italic 斜体
        粗细：属性 font-weight
             normal 标准粗细
             bold 粗一点
        字库：属性font-family
        把大小，风格，粗细，字库都写在一行里面：font:italic bold 30px "Times New Roman";
7.鼠标样式：属性cursor
8.表格：表格布局：属性:table-layout
               automatic; 单元格的大小由td的内容宽度决定
               fixed; 单元格的大小由td上设置的宽度决定
        表格边框：属性：border-collapse
                值：
                separate:边框分隔
                collapse:边框合并
9.表格边框：边框风格：属性： border-style
                        solid: 实线
                        dotted:点状
                        dashed:虚线
                        double:双线
          边框颜色：属性：border-color
                  值：red,#ff0000,rgb(255,0,0)
          边框宽度：属性：border-width
                  值：数字
        都放在一起：border:1px dotted LightSkyBlue;
        只有一个方向有边框：
                        border-top-style:solid;
                        border-top-color:red;
                        border-top-width: 50px
        有交界的边有边框： border-top-width: 50px;
                        border-left-style:solid;
        块级元素和内联元素的边框区别：
                                块级元素div默认是占用100%的宽度
                                常见的块级元素有div h1 p 等
                                而内联元素span的宽度由其内容的宽度决定
                                常见的内联元素有 a b strong i input 等
10.内边距：左内边距： 属性:padding-left
                   值：数字
                   指的是，元素中的内容，与边框之间的距离
            内边距，写1个和写4个的区别，写4个（居中）
            内边距的值少于4个：
                        如果缺少左内边距的值，则使用右内边距的值。
                        如果缺少下内边距的值，则使用上内边距的值。
                        如果缺少右内边距的值，则使用上内边距的值。
11.外边框：元素外边距
           指的是元素边框和元素边框之间的距离
          属性：
            margin-left: 左外边距
            margin-right: 右外边距
            margin-top: 上外边距
            margin-bottom: 下外边距
11.边框模型：
            <style>
                .box{
                    width:70px;
                    padding:5px;
                    margin: 10px;
                }
                div{
                    border:1px solid gray;
                    font-size:70%;
                }
            </style>
            <div>
                其他元素
            </div>
            <div class="box">
                内容宽度70px <br><br>
                内边距：5px <br> <br>
                外边距：10px <br>
            </div>
            <div>
                其他元素
            </div>
12.超链状态
        伪类，所谓的伪类即被选中的元素处于某种状态的时候
        超链状态有4种
        link - 初始状态，从未被访问过
        visited - 已访问过
        hover - 鼠标悬停于超链的上方
        active - 鼠标左键点击下去，但是尚未弹起的时候
    去除下划线：使用 text-decoration: none 文本修饰的样式来解决
13.隐藏：
        使用display:none; 隐藏一个元素，这个元素将不再占有原空间 “坑” 让出来了
        使用 visibility:hidden;隐藏一个元素，这个元素继续占有原空间，只是“看不见”
14.css文件：
            把样式代码写在style.css，并在html中包含它
            然后在html中包含该文件 <link rel="stylesheet" type="text/css" href="/study/style.css" />
-----style.css文件里，就不要再使用style标签了
        css是本地文件  href="file://d:/style.css"
15.优先级：style标签与外部文件style.css样式重复---优先使用： 最后出现的一个
          style标签上的与style属性冲突，优先使用style属性(属性最后出现)
-----如果样式上增加了!important，则优先级最高，甚至高于style属性----color:green !important;
```
***
##布局
```html
1.绝对定位：position: absolute;
          设置了绝对定位的元素，相当于该元素被从原文档中删除了
           "绝对定位的文字" 这个p 出现的位置是以父容器div 为基础的  <div class="absdiv">
                                                            这是一个定位了的div
                                                            <p class="abs" >绝对定位的文字</p>
                                                            </div>
            父容器div没有定位，p出现的位置以”最近的一个定位了的父容器” 即body 为基础
            z-index：位置重复，当z-index的值越大，就表示放上面，z-index:越小就表示放下面。
2.相对定位：position: relative;
            相对定位不会把该元素从原文档删除掉，而是在原文档的位置的基础上，移动一定的距离
3.浮动：属性：float      浮动的框可以向左或向右移动，直到它的外边缘碰到包含框或另一个浮动框的边框为止。
       值：left,right   占坑、让坑
        文字围绕图片：即让图片浮动方向和文字对齐方向一致（左）
        文字不想围绕图片(取消浮动)： clear:left;
        水平排列div，通常会用在菜单，导航栏等地方：左浮动父容器 div#floatingDiv div{
                                                      float:left;
                                                       }
4.显示方式：  隐藏：display:none; 使得被选择的元素隐藏，并且不占用原来的位置
（display）  块级：display:block; 表示块级元素
                块级元素会自动在前面和后面加上换行，并且在其上的width和height也能够生效
                div默认是块级元素
                span默认是内联元素(不会有换行,width和height也不会生效)
            内联：display:inline; 表示内联元素
                内联元素前后没有换行，并且在其上的width和height也无效。 其大小由其中的内容决定
            内联-块级：inline-block 元素处于同一行，同时还能指定大小
            其他：list-item 显示为列表
                table 显示为表格
                inline-table 显示为前后无换行的表格
                table-cell 显示为单元格
5.水平居中：内容居中  <div align="center">
                    通过设置属性align="center" 居中的内容
                    </div>
                    <div  style="text-align:center">
                    通过样式style="text-align:center" 居中的内容
                    </div>
          元素居中  默认情况下div会占用100%的宽度,所以无法观察元素是否居中--------设置本div的宽度，然后再使用样式 margin: 0 auto来使得元素居中
                    span 是内联元素，无法设置宽度，所以不能通过margin:0 auto居中------span的居中可以通过放置在div中，然后让div text-align实现居中
    内容居中： 该元素里面的文本等居中
    元素居中： 该元素本身居中（相对于它的兄弟元素居中）    
6.左侧固定：左侧固定，右边自动占满
            overflow:hidden;
            给一个元素中设置overflow:hidden，那么该元素的内容若超出了给定的宽度和高度属性，那么超出的部分将会被隐藏，不占位。
-------设置div不换行：前一个div设置为做浮动，然后下一个div标签元素试图占有“left”div的空间，但发现“left”是占据的空间，所以就紧接着它咯。
7.垂直居中：line-height：-------line-height: 100px;
           内边距方式：-------设置相同的上下内边距，实现垂直居中效果
                   --------padding: 30 0;
            table方式：  <style>
                        #d {
                        display: table-cell;
                        vertical-align: middle;
                        height:200px;
                        }
                        div{    
                            border:solid 1px lightskyblue;
                        }
                        </style>
                        <div id="d">
                            <img src="https://how2j.cn/example.gif">
                        </div>
9.左右固定：<style>
        .left{
        width:200px;
        float:left;
        background-color:pink
        }
        .right{
            width:200px;
            float:right;
            background-color:pink
        }
        .center {margin:0 200px;   background-color:lightblue}
        </style>
10.贴在下方：bottom: 0表示贴在下面
            首先把蓝色div设置为相对定位
            然后把内部的绿色div设置为绝对定位，
            #div2
            {
            position: absolute;
            bottom: 0;
             height: 30px;
            width: 100%;
            background-color: lightgreen;
            }
11.块之间的空格；<div> <span> 换行编写代码，会导致之间出现空格
            解决方法（经典解决换行）：使用float来解决。
                    float使用完毕之后，记得在下面加上 <div style="clear:both"></div> 用于使得后续的元素，不会和这些span重复在一起
```