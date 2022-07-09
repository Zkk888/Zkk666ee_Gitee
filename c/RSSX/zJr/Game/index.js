//js文件，完成游戏的动态部分

//垃圾的抛物线状态：0--女-蔡    1--蔡-垃圾桶
var status = 0;

//设置一个变量表示你放入哪个垃圾桶中
var select = 1;//默认第一个垃圾桶

//获取元素
var marisa = document.getElementById("marisa");
var pj = document.getElementById("rub_R");
var xc =document.getElementById("cai");

//垃圾的类型  二维数组帮助我们进行索引
var index1 = 0;
var index2 = 0;

// 垃圾种类的  二位数组
var  arr = [["厨余垃圾/菜叶.png","厨余垃圾/骨头.png","厨余垃圾/鸡蛋壳.png","厨余垃圾/苹果.png","厨余垃圾/香蕉皮.png"]
,["干垃圾/尿不湿.png","干垃圾/皮球.png","干垃圾/陶瓷.png","干垃圾/橡皮泥.png","干垃圾/纸杯.png"]
,["可回收垃圾/报纸.png","可回收垃圾/啤酒瓶.png","可回收垃圾/塑料袋.png","可回收垃圾/衣服.png","可回收垃圾/易拉罐.png"]
,["有害垃圾/电池.png","有害垃圾/杀虫剂.png","有害垃圾/温度计.png","有害垃圾/药水.png","有害垃圾/油漆.png"]];
// 调用该函数
//一上来就调用这个函数，让小女孩扔垃圾
CastRubbish();
//让小女孩仍垃圾
function  CastRubbish(){
	//小女孩停顿3.2s 就开始
	//延时3.2s  setTimeout
	setTimeout(function(){
		var tTubb = setInterval(function(){
			marisa.src = "img/扔垃圾.gif"
			
			setTimeout(function(){
				marisa.src = "img/魔理沙_待机.png"
			},750)
		},2500);
		
	},3200);
	
	//做抛物线的函数
	//定义两个局部变量
	//因为垃圾飞出的时候是一个抛物线  x轴匀速  y轴 是有加速度的（先减速后加速）
	
	//水平方向的速度
	var vx = 14;
	//y方向的
	var vy = -30;
	//延时3.4s进行抛出
	setTimeout(function(){
		//啤酒瓶是用来作为模板的，让其进行克隆，因此我们先隐藏后生成随机数然后确定你要显示什么
		pj.style.display = "none";
		//不间断的进行制造垃圾
		var create1 = setInterval(function(){
			
			//每隔2.57s克隆出一个垃圾
			//通过随机函数生成两个数，二维数组的值，确定你要生成的垃圾
			index1 = parseInt(Math.random()*4);//生成0123
			index2 = parseInt(Math.random()*5);
			//确定垃圾的图片路径
			var src = "img/"+arr[index1][index2];
			
			//开始克隆新的垃圾
			var newRub = pj.cloneNode(true);
			//设置定位、位置、宽高、设置路径
			newRub.style.position = "absolute";
			newRub.style.left = "136px";
			newRub.style.top = "-16px";
			newRub.style.width = "80px";
			newRub.style.height = "80px";
			newRub.src = src;
			//让新垃圾显示出来
			newRub.style.display = "block";
			//生成并且设置一个随机的id
			newRub.id = Math.random();
			//添加入div
			document.getElementById("hSec").appendChild(newRub);
			
			//不间断的产生垃圾，因此我们需要进行有动态效果
			var fly = setInterval(function(){
				//我们每隔48毫秒改变位移
				newRub.style.left = newRub.offsetLeft +vx +"px";
				//改变y方向
				newRub.style.top = newRub.offsetTop +vy +"px";
				//vy一直变化,从负数到0 到正数
				vy = vy +3;
				
				//当垃圾到达小蔡头上的时候，让其顶一下
				if(vy>26 && status==0){
					//当速度达到我们设计的大小同时你是第一阶段抛物线
					xc.src = "img/cai2.gif"
					//300 后让小蔡恢复
					setTimeout(function(){
						xc.src = "img/cai1.png"
					},300)
				}
				//小蔡顶完之后继续飞
				if(vy>29&&status==0)
				{
					vy = -30;
					status =1;
					//当前需要判断一下你要去哪个垃圾桶，然后飞过去就行（更改水平）
					if(select==1)
					{
						vx = 15;
						//如果你进入的是第一个垃圾桶，你的垃圾本身是第一个垃圾桶对应的垃圾才会加分，也就是数组的第一个角标
						if(index1 == 0)
						{
							//进行加分
							var fenshu =document.getElementById("score").innerText;//先获取分数对象
							//分数的累计设置
							document.getElementById("score").innerText = parseInt(fenshu) +10;
						}
					}
					else if(select==2)
					{
						vx=20;
						if(index1==1){
							//进行加分
							var fenshu =document.getElementById("score").innerText;//先获取分数对象
							//分数的累计设置
							document.getElementById("score").innerText = parseInt(fenshu) +10;
						}
					}
					else if(select==3)
					{
						vx=25;
						if(index1==2){
							//进行加分
							var fenshu =document.getElementById("score").innerText;//先获取分数对象
							//分数的累计设置
							document.getElementById("score").innerText = parseInt(fenshu) +10;
						}
					}
					else if(select==4)
					{
						vx=30;
						if(index1==3){
							//进行加分
							var fenshu =document.getElementById("score").innerText;//先获取分数对象
							//分数的累计设置
							document.getElementById("score").innerText = parseInt(fenshu) +10;
						}
					}
				}
				if(vy>30){
					//让垃圾不动
					clearInterval(fly);
					vy = -30;
					status=0;
					vx = 14;
					//让垃圾消失删除子节点
					document.getElementById("hSec").removeChild(newRub);
				}
				
			},48)
		},2570)
		
	},3400)
	
	
	
}








//垃圾桶点击函数
function clickbutton(dx,z){
	select = z;//获取掉入哪个垃圾桶
	//设置没有边框
	$("#section3 img").css({"border":"none"})
	//点击后出现5px的点状黄色边框
	dx.style.border = "5px   dashed  yellow"
}

//钟表倒计时
//一共60秒
var time = 60;
setTimeout(function(){
	var countDown = setInterval(function(){
		time = time -1;
		document.getElementById("count").innerText = time;
		if(time == 0)
		{
			var fenshu = document.getElementById("score").innerText;
			alert("你的分数是"+fenshu);
			window.location.reload();
		}
	},1000)
},3400)
