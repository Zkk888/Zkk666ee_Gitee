```html
1.显示和隐藏：
            <button id="b1">隐藏div</button>
            <button id="b2">显示div</button>
            <div id="d">这是一个div</div>
            <script>
            $(function(){
                $("#b1").click(function(){
                    $("#d").hide();
                });
                $("#b2").click(function(){
                    $("#d").show();
                });
            });
        </script>
2.$(function(){
    });
        为了防止文档在完全加载（就绪）之前运行 jQuery 代码。
        换句话说，写在这里面的JQuery代码都是文档加载好之后的。
        就不会有获取一个还没有加载好的图片这种问题了。
3.通过id获取元素:JQuery通过 $("#id") 就可以获取
                <script >
                    $(function(){
                        document.write( $("#d") );
                        document.close();
                    });
                </script>
                <div id="d">Hello JQuery</div>
4.增加监听器(与js的DOM对比)-----------------------------深入理解JQuery是一个javascript的框架，是对javascript的一种封装。
        $("#b1").click(function(){
                    alert("点击了按钮");
                        });   
            一步到位
```
```html
1.常见方法：取值
            <script src="https://how2j.cn/study/jquery.min.js"></script>
            <script>
                $(function(){
                    $("#b1").click(function(){
                        alert($("#input1").val());
                    });
                });
            </script>
            <button id="b1">取值</button>
            <br>
            <br>
            <input type="text" id="input1" value="默认值">
        获取元素内容,如果有子元素，保留标签
            <script>
                $(function(){
                    $("#b1").click(function(){
                        alert($("#d1").html());
                    });
                });
            </script>
        获取元素内容,如果有子元素，不包含子元素标签---alert($("#d1").text());
2.CSS:
        增加class
            <script src="https://how2j.cn/study/jquery.min.js"></script>
            <style>
                .pink{
                    background-color:pink;
                }
            </style>
            <div id="d">Hello JQuery</div>
            <button id="b1">增加背景色</button>
            <script>
                $(function(){
                    $("#b1").click(function(){
                        $("#d").addClass("pink");
                    });
                });
            </script>
        删除class
            <script>
                $(function(){
                    $("#b1").click(function(){
                        $("#d").removeClass("pink");
                    });
                });
            </script>
        切换class
            <script>
                $(function(){
                    $("#b1").click(function(){
                        $("#d").toggleClass("pink");
                    });
                });
            </script>
-------css函数------css(property,value)--第一个参数是样式属性，第二个参数是样式值
            <script>
                $(function(){
                    $("#b1").click(function(){
                        $("#d1").css("background-color","pink");
                    });
                    $("#b2").click(function(){
                        $("#d2").css({"background-color":"pink","color":"green"});
                    });
                });
            </script>
```
***
```html
1.选择器:    $("tagName")
                    根据 标签名 选择所有该标签的元素
                    <script>
                        $(function(){
                            $("#b1").click(function(){
                                $("div").addClass("pink");           
                            });
                        });
                    </script>
                    <div >
                        Hello JQuery
                    </div>
                    <div >
                        Hello JQuery
                    </div>
                    <div >
                        Hello JQuery
                    </div>
            $("#id")
                    根据 id 选择元素
                    id应该是唯一的，如果id重复，则只会选择第一个。
            $(".className")
                    根据 class 选择元素
                <div class="d">
                    Hello JQuery
                </div>
                <div class="d" >
                    Hello JQuery
                </div>
            层级
                $("div#d3 span").addClass("pink");-----选择id=d3的div下的span元素
            最先最后
                $("div:first").addClass("pink");
                $("div:last").addClass("pink");
            奇偶
                $("div:odd").toggleClass("pink");
                $("div:even").toggleClass("green");
            可见性
                $("div:visible").hide();
                $("div:hidden").show();
                    div:visible 表示选中可见的div
                    div :visible(有空格) 表示选中div下可见的元素
            属性
                    <script>
                        $(function(){
                            $("#b1").click(function(){
                                $("div[id]").toggleClass("border");
                            });
                            $("#b2").click(function(){
                                $("div[id='pink']").toggleClass("border");
                            });
                            $("#b3").click(function(){
                                $("div[id!='pink']").toggleClass("border");
                            });
                            $("#b4").click(function(){
                                $("div[id^='p']").toggleClass("border");
                            });
                            $("#b5").click(function(){
                                $("div[id$='k']").toggleClass("border");
                            });
                            $("#b6").click(function(){
                                $("div[id*='ee']").toggleClass("border");
                            });
                        });
                    </script>
            表单对象--表单对象选择器 ----指的是选中form下会出现的输入元素（选择到这些表单元素，为他们设置函数操作--事件）
                    <script>
                        $(function(){
                            $(".b").click(function(){     //b是class(一类)
                                var value = $(this).val();   //.val()取值
                                $("td[rowspan!=13] "+value).toggle(500);//----------------$("td[rowspan!=13] 后面有一个空格，表示层级选择器，如果没有就会出错
                            });                                         //----------------toggle(500) 表示在显示与隐藏之间来回切换，生效时间是500毫秒
                        });
                    </script>value=
                            :input 会选择所有的输入元素，不仅仅是input标签开始的那些，还包括textarea,select和button
                            :button 会选择type=button的input元素和button元素
                            :radio 会选择单选框
                            :checkbox会选择复选框
                            :text会选择文本框，但是不会选择文本域
                            :submit会选择提交按钮
                            :image会选择图片型提交按钮
                            :reset会选择重置按钮
            表单对象属性：
                            :enabled会选择可用的输入元素 注：输入元素的默认状态都是可用
                            :disabled会选择不可用的输入元素
                            :checked会选择被选中的单选框和复选框 注： checked在部分浏览器上(火狐,chrome)也可以选中selected的option
                            :selected会选择被选中的option元素
            当前元素:(就是为自己本身设置事件)
                    <script>
                        $(function(){
                            $("#b1").click(function(){
                                $(this).hide();
                            });
                        }
筛选器:(对比DOM)
                        首先通过 $("div") 选择了多个div元素，接下来做进一步的筛选
                        first() 第1个元素
                        last() 最后一个元素
                        eq(num) 第num个元素
                                <script> 
                                    $(function(){
                                        $("#b1").click(function(){
                                            $("div").first().toggleClass("pink");
                                        });
                                        $("#b2").click(function(){
                                            $("div").last().toggleClass("pink");
                                        });
                                        $("#b3").click(function(){
                                            $("div").eq(4).toggleClass("pink");
                                        });
                                    });
                   父 祖先
                        parent() 选取最近的一个父元素
                        parents() 选取所有的祖先元素
                                    $("#currentDiv").parent().toggleClass("b");
                                    $("#currentDiv").parents().toggleClass("b");
                   儿子 后代
                        children(): 筛选出儿子元素 (紧挨着的子元素)
                        find(selector): 筛选出后代元素
                                    $("#currentDiv").children().toggleClass("b");
                                    $("#currentDiv").find("div").toggleClass("b");
                   同级
                         siblings(): 同级(同胞)元素
                        $("#currentDiv").siblings().toggleClass("b");
属性：回顾attribute[0].nodename 和childnode
            获取
                   alert("align属性是:" + $("#h").attr("align") );
                   alert("game属性是:" + $("#h").attr("game"));
            修改
                   $("#h").attr("align","right") ; 
            删除
                   $("#h").removeAttr("align");
            prop用来获取与设置元素的属性。
                   对于自定义属性和选中属性:选中属性指的是 checked,selected 这2种属性
                        1. 对于自定义属性 attr能够获取，prop不能获取
                        2. 对于选中属性
                                attr 只能获取初始值， 无论是否变化
                                prop 能够访问变化后的值，并且以true|false的布尔型返回。
                                    (自定义属性就是undefined)
效果：       显示 隐藏 切换--show(1000), hide(1000),toggle(1000)
            向上滑动 向下滑动 滑动切换 ---slideUp(), slideDown(),slideToggle()
            淡入 淡出 淡入淡出切换 指定淡入程度 ---fadeIn(), fadeOut(),fadeToggle() fadeTo()
                                          ---fadeTo跟的参数是0-1之间的小数。 0表示不淡入，1表示全部淡入
            自定义动画效果
                        默认情况下，html中的元素都是固定，并且无法改变的位置的。 为了使用animate()自定义动画效果，需要通过css把元素的position设置为relative、absolute或者fixed。  
                        animate()第一个参数为css样式
                        animate()第二个参数为延时毫秒
                                div.animate({left:'100px'},2000);
                                div.animate({left:'0px',top:'50px',height:'50px'},2000);
            回调函数
                        效果一般需要一定的时间，并且这个时间可长可短，无法精确的确定该效果何时结束。
                        只需要在调用效果方法的最后一个参数传入一个function，当效果结束的时候，就会自动调用该function了。       
                                div.animate({left:'0px',top:'50px',height:'50px'},2000,function(){alert("动画演示结束");}
```
***
```html
事件：       加载：
                页面加载有两种方式表示--1. $(document).ready();2. $(); 这种比较常用
                图片加载用load()函数
                        <script>
                            $(document).ready(function(){
                                $("#message1").html("页面加载成功");
                            });
                            $(function(){
                                $("#img").load(function(){
                                    $("#message2").html("图片加载成功");
                                });
                            });
            点击：
                click() 表示单击
                dblclick() 表示双击
                注: 空白键和回车键也可以造成click事件，但是只有双击鼠标才能造成dblclick事件
            键盘:
                keydown 表示按下键盘
                keypress 表示按住键盘
                keyup 表示键盘弹起
                这三者的区别分别表现在发生的 先后顺序，获取到的键盘按钮值，已经对输入框的文本取值这三方面   
                            先后顺序： 按照 keydown keypress keyup 顺序发生
                            键盘按钮值：
                                通过event对象的which属性获取键盘的值
                                keydown和keyup 能获取所有按键，不能识别大小写
                                keypress 不能获取功能键，如F1 SHIFT等，能够识别大小写
                            文本取值：
                                keydown和keypress：不能获取最后一个字符
                                keyup： 获取所有字符
            鼠标：
                mousedown 表示鼠标按下
                mouseup表示鼠标弹起
                mousemove表示鼠标进入
                mouseenter表示鼠标进入
                mouseover表示鼠标进入
                mouseleave表示鼠标离开
                mouseout表示鼠标离开
                       进入：mousemove ：当鼠标进入元素，每移动一下都会被调用
                            mouseenter ：当鼠标进入元素，调用一下，在其中移动，不调用
                            mouseover：当鼠标进入元素，调用一下，在其中移动，不调用
                            mouseenter 和 mouseover的区别
                                        mouseenter: 当鼠标经过其子元素不会被调用
                                        mouseover：当鼠标经过其子元素会被调用
                            mouseleave 和 mouseout的区别
                                        mouseleave: 当鼠标经过其子元素不会被调用
                                        mouseout：当鼠标经过其子元素会被调用
                            $(function(){
                                $("#downup").mousedown(function(){
                                    $(this).html("鼠标按下");
                                });
                                $("#downup").mouseup(function(){
                                    $(this).html("鼠标弹起");
                                });
                                var moveNumber  =0;
                                $("#move").mousemove(function(){
                                    $("#move span.number" ).html(++moveNumber);
                                });
焦点：                       <script>
                                    $(function(){
                                    $("input").focus(function(){
                                        $(this).val("获取了焦点");
                                    });
                                    $("input").blur(function(){
                                    $(this).val("失去了焦点");
                                });
                                });
                            </script>
改变：           change() 内容改变
        注： 对于文本框，只有当该文本失去焦点的时候，才会触发change事件。
                            <script>
                                $(function(){
                                    $("#input1").change(function(){
                                        var text = $(this).val();
                                        $("#message").html("input1的内容变为了"+text);
                                    });
                                }
                                });
                            </script> 
提交：         <script src="https://how2j.cn/study/jquery.min.js"></script>
                <form id="form" action="https://how2j.cn/study/login.jsp">
                    账号 : <input name="name" type=""> <br>
                    密码: <input name="password" type=""><br>
                    <input type="submit" value="登陆">
                </form>
            <script>
                $(function(){
                    $("#form").submit(function(){
                        alert("提交账号密码");
                    });
                });
            </script>
绑定事件：$("selector").on("event",function);
            <script>
                $(function(){
                    $("#b").on("click",function(){
                        $("#message").html("单击按钮");
                    });
                    $("#b").on("dblclick",function(){
                        $("#message").html("双击按钮");
                    });
                });
            </script>
触发事件：       $("#b").trigger("dblclick");
                文档加载好之后，就触发dblclick双击事件，而不是通过去手动双击。
```     
***
```html
AJAX：
            <script>
                $(function(){
                    $("#name").keyup(function(){
                        var page = "/study/checkName.jsp";
                        var value = $(this).val();
                        $.ajax({
                            url: page, 
                            data:{"name":value}, 
                            success: function(result){
                                $("#checkResult").html(result);
                            }
                        });           #checkResult就是/study/checkName.jsp的响应结果
                    });
                });
            </script>
使用get方式提交ajax：
            $.get(
                page,
                {"name":value},
                function(result){
                $("#checkResult").html(result);
            }
使用post方式提交ajax：
            $.post(
                page,
                {"name":value}, 
                function(result){
                $("#checkResult").html(result);
                }
最简单调用
            <script src="https://how2j.cn/study/jquery.min.js"></script>
            <div id="checkResult"></div>
            输入账号 :<input id="name" type="text">
            <script>
                $(function(){
                    $("#name").keyup(function(){
                        var value = $(this).val();
                        var page = "/study/checkName.jsp?name="+value;
                        $("#checkResult").load(page);
                    });
                });
            </script>
格式化form下的输入数据
            <form id="form">
                输入账号 :<input id="name" type="text" name="name"> <br>
                输入年龄 :<input id="age" type="text" name="age"> <br>
                输入手机号码 :<input id="mobile" type="text" name="mobile"> <br>
            </form>
            <script>
                $(function(){
                    $("input").keyup(function(){
                        var data = $("#form").serialize();
                        var url = "https://how2j.cn/study/checkName.jsp";
                        var link = url+"?"+ data;、
                        $("a").html(link);
                        $("a").attr("href",link);
                    });
                });
```
***
```html
数组：   遍历
                var a = new Array(1,2,3);
                $.each( a, function(i, n){
                document.write( "元素[" + i + "] : " + n + "<br>" );
                })
                document.close();
        去除重复
                var a = new Array(5,2,4,2,3,3,1,4,2,5);
                a.sort();
                $.unique(a);
        是否存在$.inArray-------$.inArray 返回元素在数组中的位置 ，如果不存在返回-1
                var a = new Array(1,2,3,4,5,6,7,8);
                document.write($.inArray(9,a));
                document.close();
        字符串操作：
                去除首尾空白
                    document.write($.trim(" Hello JQuery    "));
                    document.close();
                    ------$.unique(arr) 和arr.sort()使用后，arr的内容会变化;
                    ------但是 $.trim(string)需要再赋值给string： string=$.trim(string)。
                    ------string对象是不可变对象的原因，$.trim(string)返回的是另外一个对象了，所以需要重新给变量赋值
        将JSON格式的字符串，转换为JSON对象
                    <script>
                        var s1 = "{\"name\":\"盖伦\"";
                        var s2 = ",\"hp\":616}";
                        var s3 = s1+s2;
                        document.write("这是一个JSON格式的字符串:" + s3);
                        document.write("<br>");
                        var gareen = $.parseJSON(s3);
                        document.write("这是一个JSON对象: " + gareen);
                    </script>
        JQuery转DOM顶---通过get(0)或者[0] 把JQuery对象转为DOM对象
                    <script>
                        $(function(){
                            $("#b1").click(function(){
                                var div= $("#d");
                                var d = div[0];
                                var s ="JQuery对象是 " + div;
                                s +="\n对应的DOM对象是 " + d
                                alert(s);
                            });
                        });
                    </script>
        DOM转JQuery---通过$() 把DOM对象转为JQuery对象
                    <script>
                        $(function(){
                            $("#b1").click(function(){
                                var div= document.getElementById("d");
                                var d = $(div);
                                var s ="DOM对象是 " + div;
                                s +="\n对应的JQuery对象是 " + d
                                alert(s);
                            });
                        });
                    </script>
```
