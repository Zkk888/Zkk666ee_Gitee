##8.1用QPinter画图
```java
要在绘图设备（paint device，一般是一个控件）上开始绘制，我们只要创建一个QPainter，把绘图设备指针传给QPainter对象。例如：
oid MyWidget::paintEvent(QPaintEvent *event)
{
 QPainter painter(this);
 ...
}

使用QPainter的draw…()函数我们可以绘制各种图形。图8.1给出了主要的一些。绘制的方式由QPainter的设置决定。设置的一部分是从绘图设备得到的，其他是初始化时的默认值。三个主要的设置为：画笔，刷子和字体。
画笔用来绘制直线和图形的边框。包含颜色，宽度，线型，角设置和连接设置。
刷子是填充几何图形的方式。包含颜色，方式设置，也可以是一个位图或者渐变色。
字体用来绘制文本。字体的属性很多，如字体名，字号等。
 
这些设置随时可以改变，可用QPen，QBrush，QFont对象调用setPen()，setBrush()，setFont()修改。
 
Figure 8.1. QPainter's most frequently used draw...() functions

Figure 8.2. Cap and join styles


Figure 8.3. Pen styles


Figure 8.4. Predefined brush styles

 
现在来看看具体的例子。下面的代码是绘制图8.5(a)中椭圆的代码：
QPainter painter(this);
painter.setRenderHint(QPainter::Antialiasing, true);
painter.setPen(QPen(Qt::black, 12, Qt::DashDotLine, Qt::RoundCap));
painter.setBrush(QBrush(Qt::green, Qt::SolidPattern));
painter.drawEllipse(80, 80, 400, 240);
调用函数setRenderHint(QPainter::Antialiasing,true)，使绘制时边缘平滑，使用颜色浓度的变化，把图形的边缘转换为象素时引起的扭曲变形尽可能减少，在支持这一功能的平台或者绘图设备上得到一个平滑的边缘。
Figure 8.5. Geometric shape examples

 
下面的代码是图8.5(b)中绘制扇形的代码：
QPainter painter(this);
painter.setRenderHint(QPainter::Antialiasing, true);
painter.setPen(QPen(Qt::black, 15, Qt::SolidLine, Qt::RoundCap,
 Qt::MiterJoin));
painter.setBrush(QBrush(Qt::blue, Qt::DiagCrossPattern));
painter.drawPie(80, 80, 400, 240, 60 * 16, 270 * 16);
函数drawPie()的最后两个参数值的单位为一度的十六分之一。

下面的代码是图8.5(c)中绘制贝赛尔曲线的代码：
QPainter painter(this);
painter.setRenderHint(QPainter::Antialiasing, true);
QPainterPath path;
path.moveTo(80, 320);
path.cubicTo(200, 80, 320, 80, 480, 320);
painter.setPen(QPen(Qt::black, 8));
painter.drawPath(path);

通过连接基本图形元素，直线，椭圆，多段线，圆弧，二次和三次贝塞尔曲线等，QPainterPath类能确定任何矢量图形。因此，绘图路径（Painter paths）是最基本的绘制元素，任何图形和图形的组合都可以同路径（path）表示。
一个路径能够确定一个轮廓，由这个轮廓确定的区域可以由刷子来填充。在图8.5(c)中我们没有设置刷子，因此只绘制了轮廓。

以上的三个例子都是使用了默认的刷子（Qt::SolidePattern，Qt::DiagCrossPattern，Qt::NoBrush）。在现在的应用程序中，单色填充已经很少使用，渐变色填充开始收到欢迎。渐变是依靠颜色的变化实现两种或者多种颜色之间平滑的过渡。渐变通常用来处理3D效果，如使用Plastique渐变方式来表现QPushButtons。

Qt支持三种类型的渐变：线形渐变，圆锥渐变和圆形渐变（linear, conical, and radial）。下一节的OvenTimer例子就是在一个控件中使用了所有这三种渐变。

线形渐变由两个控制点和直线上的一系列颜色点组成。图8.6由下面的代码得到：在两个控制点之间，在三个不同的位置确定了三个不同的颜色值。位置有0到1的浮点数得到，0为第一个控制点，1为第二个控制点。不同位置点之间的颜色由差值计算得到。
LinearGradient gradient(50, 100, 300, 350);
gradient.setColorAt(0.0, Qt::white);
gradient.setColorAt(0.2, Qt::green);
gradient.setColorAt(1.0, Qt::black);
Figure 8.6. QPainter's gradient brushes

 
圆形渐变由颜色组，圆心(xc,yc)，半径r和焦点(xf,yf)定义。圆心和半径定义一个圆，颜色从焦点开始扩散到周围，焦点可以是圆心也可以是圆内的任意一个点。
圆锥渐变由圆心(xc,yc)和一个角度a定义。颜色从圆心开始像表的秒针一样扩散。
我们已经提到了QPainter的画笔，刷子和字体设置。此外，QPainter还有其他一些设置影响图形和文字的绘制：
1. 背景刷子，当背景模式为Qt::OpaqueMode（缺省值为Qt::transparentMode）时，背景刷子用来填充几何图形，文字，和位图的背景（在绘图刷子的下面）
2. 刷子的起点：刷子的起始绘制点，通常为控件的左上角。
3. 剪辑区域，剪辑区域为绘图设备上可以绘制的区域，在剪辑区域意外进行的绘制是无效的。
4. 视口，窗口，世界坐标：这三个决定了QPainter的逻辑坐标映射到物理坐标的方式。通常，逻辑坐标和物理坐标是重合的。坐标系统在下一节介绍。
5. 组合方式：组合方式决定绘制设备上新绘制的象素和已经存在的象素的影响方式。缺省方式为覆盖式（source over），新象素画在已有元素的上面。只是有限一个绘图设备支持组合方式的设置，将在本章后面介绍
在任何时候，我们可以调用save()把QPainter当前的设置保存在一个内部栈里，然后调用restore()进行恢复。我们能够临时改变QPainter的一些设置，然后恢复先前的值。
```
##8.2坐标变换
```java
在QPainter的初始坐标系统中，点(0,0)位于绘图设备的左上角。X轴坐标向右递增，y轴向下递增，一个象素占据1×1的面积。
需要说明的一点是一个象素的中心位于坐标的一半处。例如，左上角位于点(0,0)和点(1,1)之间区域的象素，它的中心位于(0.5,0.5)。如果我们使用QPainter绘制一个位置在(100,100)的象素，QPainter会在每个坐标值上增加0.5，以坐标(100.5,100.5)为中心绘制这个象素。
一个需要注意的事情是，一个象素的中心位于象素坐标的“半象素”坐标。例如，窗口左上角象素占据从点(0,0)到(1,1)的位置，它的中心位于(0.5,0.5)。如果我们需要QPainter在点(100,100)的坐标处绘制另一个象素，QPainter将会在两个坐标轴方向偏移0.5个坐标点，即象素的中心点将会位于(100.5,100.5)。
这个偏移看起来有些教条，但是实际上有这重要的作用。首先，在禁止消除锯齿功能（缺省设置）时才进行0.5的偏移。如果许可了消除锯齿功能，QPainter会在(100,100)的位置绘制一个黑色的象素。事实是QPainter在(99.5,99.5)，(99.5,100.5)，(100.5,99.0)，(100.5,100.5)绘制亮灰色象素，这样产生的效果就是一个黑色象素位于四个象素的焦点(100,100)处。如果我们不需要这个功能，可以把坐标偏移半个象素。
在绘制直线，矩形，椭圆时，上述规则都是适用的。图8.7表明了在不用消除锯齿功能时，用不同的笔宽度绘制矩形drawRect(2,2,6,5)的不同结果。需要特别注意用1象素的笔宽绘制6*5的矩形时实际的矩形面积为7*6。这和以前的Qt版本不同，但是这个功能对绘制看缩放的，独立于分辨率的矢量图形很有帮助。
Figure 8.7. Drawing a 6 x 5 rectangle with no antialiasing

 
现在我们已经理解了Qt的默认坐标系同，现在再来了解QPainter的视口（viewport），窗口（window）和世界坐标系矩阵（world matrix）的变化。（在这一节中，窗口（window）不是控件的窗口，视口（viewport）也和QScrollArea的视口也没有联系）
窗口和视口是紧密联系在一起的。视口是由物理坐标确定的任意矩形。窗口是由逻辑坐标表示的视口大小。QPainter在进行绘制时，我们给QPainter的是逻辑坐标，根据视口和窗口的设置，这些逻辑坐标通过线形变换，转换为物理坐标。
通常，窗口和视口的大小和绘图设备是一致的。例如，一个320*200的控件，视口和窗口都是一个320*200的矩形，起始点(0,0)位于左上角。这时，逻辑坐标和物理坐标是相同的。
视口窗口机制是为了绘制与绘图设备的大小和分辨率无关的图形。如果我们的逻辑坐标设置为从(-50,-50)到(+50,+50)的矩形，(0,0)点在中心。如下这样设置窗口：
painter.setWindow(-50, -50, 100, 100); 
(-50,-50)确定了原点，(100,100)确定矩形的宽和高。在窗口中，逻辑坐标(-50,-50)相当于物理坐标中的原点(0,0)，(+50,+50)相当于物理坐标的点(320,320)。视口的设置没有改变。
Figure 8.8. Converting logical coordinates into physical coordinates

 
现在来说明世界坐标系矩阵。窗口视口可以转换变形，世界坐标系矩阵也是一个用来图形变换的转换矩阵。用来平移，缩放，旋转，剪切图形。例如，如果要绘制一行倾斜45°的文字，代码如下：
QMatrix matrix;
matrix.rotate(45.0);
painter.setMatrix(matrix);
painter.drawText(rect, Qt::AlignCenter, tr("Revenue"));

传给drawText()函数的逻辑坐标由世界矩阵进行旋转，然后根据窗口视口设置映射到物理坐标。
如果我们指定了多个坐标变换，按照设置顺序应用。例如，以(10,20)做为中心旋转45°，可以把原点移动到(10,20)，然后旋转，再把窗口原点平移到原来的位置：
QMatrix matrix;
matrix.translate(-10.0, -20.0);
matrix.rotate(45.0);
matrix.translate(+10.0, +20.0);
painter.setMatrix(matrix);
painter.drawText(rect, Qt::AlignCenter, tr("Revenue"));

一个简单的方法是使用QPianter的转换函数translate()，scale()，rotate()和shear()。
painter.translate(-10.0, -20.0);
painter.rotate(45.0);
painter.translate(+10.0, +20.0);
painter.drawText(rect, Qt::AlignCenter, tr("Revenue"));

但是，如果我们反复需要同一个矩阵，最好还是把它保存到QMatrix中，在需要的时候给QPainter设置。
为了更好的解释绘图的坐标变换，我们看一下图8.9所示OvenTimer控件的代码。OvenTimer以厨房计时器为模型，在烤炉没有自带的计时器之前，这种定时器使用很广泛。用户点击定时器上面的一个刻度值，指针就从这个刻度值开始，自动逆时针旋转，到达刻度0的位置，这时，OvenTimer发出timeout()信号。
Figure 8.9. The OvenTimer widget

 
头文件oventimer.h，从QWidget继承，重写了paintEvent()和mousePressEvent()函数。 
classOvenTimer:publicQWidget
{
Q_OBJECT
public:
OvenTimer(QWidget*parent=0);
voidsetDuration(intsecs);
intduration()const;
voiddraw(QPainter*painter);
signals:
voidtimeout();
protected:
voidpaintEvent(QPaintEvent*event);
voidmousePressEvent(QMouseEvent*event);
private:
QDateTimefinishTime;
QTimer*updateTimer;
QTimer*finishTimer;
};


源文件oventimer.cpp，首先是一些常量的定义，确定定时器的外观。 
 
在构造函数中，我们创建了两个QTimer对象：updateTimer每一秒中更新控件的外观，finishTimer在定时器到达0点时发出timeOut信号。finishTimer只需要一次timeOut，所以调用了setSingleShot(true)。通常计时器QTimer自创建开始就计时，直到它们停止或者销毁。最后一个connect语句用来定时结束时停止计时器。

函数setDuration()设置计时器的时间周期，以秒为单位。结束时间由当前时间（由QDateTime::currentDateTime()得到）加上定时周期得到，保存在finishTime中。最后调用update()用新的计时周期重新绘制控件。

finishTime变量为QDateTime类型，因此变量中包含当前的日期和时间。我们需要避免一个循环错误，例如当前时间为午夜以前而结束时间为午夜以后。

函数duration()函数返回在定时结束之前还剩下的时间。如果计时器没有启动，则返回0。

如果用户点击了控件，我们就找到距离点击点最近的一个刻度值（当然有细微的误差）我们使用得到的刻度值设置新的定时周期。然后开始重新绘制控件。指针开始逆时针移动直到计时结束。

在paintEvent()中，设置视口与控件的尺寸一致，设置窗口为(50,50,100,100)，即有点(-50,-50)到(50,50)的矩形。qMin()模板函数得到两个参数中的最小值，调用draw()函数绘制。
Figure 8.10. The OvenTimer widget at three different sizes

现在我们看一下draw()函数，首先我们绘制一个小的倒三角形表示控件的0位置。这个三角形由三个坐标指定，使用函数drawPolygon()绘制它。
 
 static const int triangle[3][2] = {
 { -2, -49 }, { +2, -49 }, { 0, -47 }
 };
 QPen thickPen(palette().foreground(), 1.5);
 QPen thinPen(palette().foreground(), 0.5);
 QColor niceBlue(150, 150, 200);
 painter->setPen(thinPen);
 painter->setBrush(palette().foreground());
 painter->drawPolygon(QPolygon(3, &triangle[0][0]));
 
视口窗口机制的好处就在于我们可以直接在绘图函数中指定坐标值，根据自动坐标变换能适应控件的各种大小。
在绘制最外面的一个圆形我们使用了圆锥渐变。渐变的中心点位于(0,0)，角度为－90°。
QConicalGradient coneGradient(0, 0, -90.0);
coneGradient.setColorAt(0.0, Qt::darkGray);
coneGradient.setColorAt(0.2, niceBlue);
coneGradient.setColorAt(0.5, Qt::white);
coneGradient.setColorAt(1.0, Qt::darkGray);
painter->setBrush(coneGradient);
painter->drawEllipse(-46, -46, 92, 92);
绘制里面的圆形时使用了圆形渐变。圆心和渐变的中心点位于(0,0)，渐进半径为20。
QRadialGradient haloGradient(0, 0, 20, 0, 0);
haloGradient.setColorAt(0.0, Qt::lightGray);
haloGradient.setColorAt(0.8, Qt::darkGray);
haloGradient.setColorAt(0.9, Qt::white);
haloGradient.setColorAt(1.0, Qt::black);
painter->setPen(Qt::NoPen);
painter->setBrush(haloGradient);
painter->drawEllipse(-20, -20, 40, 40);
在绘制刻度时，我们旋转控件的坐标系。在原来的坐标系中，0分钟刻度在最上面，现在0刻度被移动到相当于剩余时间的位置。坐标旋转后我们绘制矩形的突起手柄，它的旋转角度和坐标旋转角度相同。
QLinearGradient knobGradient(-7, -25, 7, -25);
 knobGradient.setColorAt(0.0, Qt::black);
 knobGradient.setColorAt(0.2, niceBlue);
 knobGradient.setColorAt(0.3, Qt::lightGray);
 knobGradient.setColorAt(0.8, Qt::white);
 knobGradient.setColorAt(1.0, Qt::black);
 painter->rotate(duration() * DegreesPerSecond);
 painter->setBrush(knobGradient);
 painter->setPen(thinPen);
 painter->drawRoundRect(-7, -25, 14, 50, 150, 50);
 for (int i = 0; i <= MaxMinutes; ++i) {
 if (i % 5 == 0) {
 painter->setPen(thickPen);
 painter->drawLine(0, -41, 0, -44);
 painter->drawText(-15, -41, 30, 25,
 Qt::AlignHCenter | Qt::AlignTop,
 QString::number(i));
 } else {
 painter->setPen(thinPen);
 painter->drawLine(0, -42, 0, -44);
 }
 painter->rotate(-DegreesPerMinute);
 }
在for循环中，我们沿着最外层圆形的边绘制时间记号，每隔5分钟一次。记号值画在刻度的下面。在每一次循环结束，坐标旋转7°，相当于1分钟。这样再次绘制标记时，虽然我们传给drawLine()和drawText()坐标值没有变，但是却能绘制在不同的地方。
这个代码中的for循环有一个小的缺陷，如果我们执行更多的循环就能很明显出现。我们每次调用rotate()，当前世界坐标系矩阵乘以一个旋转矩阵，得到一个新的世界坐标系矩阵。由于浮点数运算时产生的四舍五入误差就会累加，世界坐标系矩阵就越发不准确。我们可以重新设计for循环避免这个问题，在每一次循环中，使用save()和restore()函数保存和重新加载原始的坐标系。
for (int i = 0; i <= MaxMinutes; ++i) {
 painter->save();
 painter->rotate(-i * DegreesPerMinute);
 if (i % 5 == 0) {
 painter->setPen(thickPen);
 painter->drawLine(0, -41, 0, -44);
 painter->drawText(-15, -41, 30, 25,
 Qt::AlignHCenter | Qt::AlignTop,
 QString::number(i));
 } else {
 painter->setPen(thinPen);
 painter->drawLine(0, -42, 0, -44);
 }
 painter->restore();
}

另一种实现计时器的方法是不进行坐标变换，使用算术函数sin()和cos()计算刻度位置。但是如果想绘制文本，还是需要旋转坐标系。
constdoubleDegreesPerMinute=7.0;
constdoubleDegreesPerSecond=DegreesPerMinute/60;
constintMaxMinutes=45;
constintMaxSeconds=MaxMinutes*60;
constintUpdateInterval=1;

OvenTimer::OvenTimer(QWidget*parent)
:QWidget(parent)
{
finishTime=QDateTime::currentDateTime();
updateTimer=newQTimer(this);
connect(updateTimer,SIGNAL(timeout()),this,SLOT(update()));
finishTimer=newQTimer(this);
finishTimer->setSingleShot(true);
connect(finishTimer,SIGNAL(timeout()),this,SIGNAL(timeout()));
connect(finishTimer,SIGNAL(timeout()),updateTimer,SLOT(stop()));
}
voidOvenTimer::setDuration(intsecs)
{
if(secs>MaxSeconds){
secs=MaxSeconds;
}elseif(secs<=0){
secs=0;
}
finishTime=QDateTime::currentDateTime().addSecs(secs);
if(secs>0){
updateTimer->start(UpdateInterval*1000);
finishTimer->start(secs*1000);
}else{
updateTimer->stop();
finishTimer->stop();
}
update();
}
intOvenTimer::duration()const
{
intsecs=QDateTime::currentDateTime().secsTo(finishTime);
if(secs<0)
secs=0;
returnsecs;
}
voidOvenTimer::mousePressEvent(QMouseEvent*event)
{
QPointFpoint=event->pos()-rect().center();
doubletheta=atan2(-point.x(),-point.y())*180/3.14159265359;
setDuration(duration()+int(theta/DegreesPerSecond));
update();
}
voidOvenTimer::paintEvent(QPaintEvent*/*event*/)
{
QPainterpainter(this);
painter.setRenderHint(QPainter::Antialiasing,true);
intside=qMin(width(),height());
painter.setViewport((width()-side)/2,(height()-side)/2,
side,side);
painter.setWindow(-50,-50,100,100);
draw(&painter);
}
voidOvenTimer::draw(QPainter*painter)
{
staticconstinttriangle[3][2]={
{-2,-49},{+2,-49},{0,-47}
};
QPenthickPen(palette().foreground(),1.5);
QPenthinPen(palette().foreground(),0.5);
QColorniceBlue(150,150,200);
painter->setPen(thinPen);
painter->setBrush(palette().foreground());
painter->drawPolygon(QPolygon(3,&triangle[0][0]));
QConicalGradientconeGradient(0,0,-90.0);
coneGradient.setColorAt(0.0,Qt::darkGray);
coneGradient.setColorAt(0.2,niceBlue);
coneGradient.setColorAt(0.5,Qt::white);
coneGradient.setColorAt(1.0,Qt::darkGray);
painter->setBrush(coneGradient);
painter->drawEllipse(-46,-46,92,92);
QRadialGradienthaloGradient(0,0,20,0,0);
haloGradient.setColorAt(0.0,Qt::lightGray);
haloGradient.setColorAt(0.8,Qt::darkGray);
haloGradient.setColorAt(0.9,Qt::white);
haloGradient.setColorAt(1.0,Qt::black);
painter->setPen(Qt::NoPen);
painter->setBrush(haloGradient);
painter->drawEllipse(-20,-20,40,40);
QLinearGradientknobGradient(-7,-25,7,-25);
knobGradient.setColorAt(0.0,Qt::black);
knobGradient.setColorAt(0.2,niceBlue);
knobGradient.setColorAt(0.3,Qt::lightGray);
knobGradient.setColorAt(0.8,Qt::white);
knobGradient.setColorAt(1.0,Qt::black);
painter->rotate(duration()*DegreesPerSecond);
painter->setBrush(knobGradient);
painter->setPen(thinPen);
painter->drawRoundRect(-7,-25,14,50,150,50);
for(inti=0;i<=MaxMinutes;++i){
if(i%5==0){
painter->setPen(thickPen);
painter->drawLine(0,-41,0,-44);
painter->drawText(-15,-41,30,25,
Qt::AlignHCenter|Qt::AlignTop,
QString::number(i));
}else{
painter->setPen(thinPen);
painter->drawLine(0,-42,0,-44);
}
painter->rotate(-DegreesPerMinute);
}
}
```
##8.3使用QImage进行高质量绘制
```java
在进行绘图时，我们经常要面对速度和效率两者之间矛盾。在X11和MacOsX系统上，在QWidget和QPixmap绘图要依赖平台自身的绘图引擎。在X11上，与X server的通信很少，Qt只是发送绘图命令而不是真正的绘图数据。这种画法的不足是Qt要收到平台自身绘图引擎的限制。
在X11上，消除锯齿和支持分数坐标这些功能只有在Xserver上安装了XRender扩展才能实现；
在MacOsX平台，它自己的绘图引擎在绘制多段线时使用了和X11和Windows不同的算法，因此得到的结果会有稍许差别。
当准确性比效率重要时，我们可以先绘制在QImage上，然后把结果拷贝到屏幕。在QImage绘图使用Qt自己的绘图引擎，因此在所有平台上都能得到一致的结果。使用这个方法的额外工作是用QImage::Format_RGB32或者QImage::Format_ARGB32_Premutiplied参数创建QImage对象。
QImage::Format_ARGB32_Premutiplied和传统的ARGB32格式（0xaarrggbb）格式完全一致，不同在于红，绿，蓝三个通道值都“乘以”了alpha通道值。这样，0x00到0xFF的RGB颜色值范围变为0x00到alpha通道值。例如50％透明度的蓝色用ARGB格式表示为0x7F0000FF，在用Format_ARGB32_Premutiplied表示时为0x7F00007F，同理，75％透明度的黑绿色在ARGB格式中表示为0x3F008000，在Format_ARGB32_Premutiplied格式中表示为0x3F002000。
如果我们想用消除锯齿的方式绘制一个控件，并希望在没有XRender扩展的X11平台上也得到很好的结果，在原来需要依靠XRender的paintEvent()函数代码如下：
void MyWidget::paintEvent(QPaintEvent *event)
{
 QPainter painter(this);
 painter.setRenderHint(QPainter::Antialiasing, true);
 draw(&painter);
}
下面的代码为重写的paintEvent()，使用了Qt的平台独立的绘图引擎：
void MyWidget::paintEvent(QPaintEvent *event)
{
 QImage image(size(), QImage::Format_ARGB32_Premultiplied);
 QPainter imagePainter(&image);
 imagePainter.initFrom(this);
 imagePainter.setRenderHint(QPainter::Antialiasing, true);
 imagePainter.eraseRect(rect());
 draw(&imagePainter);
 imagePainter.end();
 QPainter widgetPainter(this);
 widgetPainter.drawImage(0, 0, image);
}
在上面的代码中，我们创建了一个Format_ARGB32_Premultiplied 格式的QIamge，大小和控件相同，创建一个QPainter绘制这个图像。QPainter::initFrom()调用用控件的设置初始化画笔，刷子和字体。然后想以前一样绘制。最后，创建控件的QPainter对象，把图片拷贝到控件上。
这种方式能够在不同的平台上得到效果一样的结果，但是绘制的文字除外，因为这取决于安装的字体。
Qt绘图引擎的另外一个尤为有用的功能是它能支持混和模式。在进行绘图时，原图像和目标图像能够组合起来。这个混和支持多种绘图操作：如笔，刷子，渐变色，图像等。
缺省的组合模式为QImage::CompositionMode_SourceOver ，即原象素（正在绘制的象素）和目标象素（已经存在的象素）混和，原象素的alpha分量定义为最终的透明度。图8.11显示了不同的模式下绘制的半透明蝴蝶的效果。 

Figure 8.11. QPainter's composition modes

函数QPainter::setCompositionMode()用来设置组合模式。下面的代码创建一个QImage，包含一个蝴蝶和一个棋盘格子的混和：
QImage resultImage = checkerPatternImage;
QPainter painter(&resultImage);
painter.setCompositionMode(QPainter::CompositionMode_Xor);
painter.drawImage(0, 0, butterflyImage);
一个需要注意的问题是，QImage::CompositionMode_Xor模式对alpha通道也同样适用。如果用白颜色0xFFFFFFFF同它自己混和，得到的将是透明色0x00000000，而不是0xFF000000。
```
##8.4打印
```java
在Qt中，打印与在QWidget，QPixmap或者QImage绘图很相似，一般步骤如下：
1、创建绘图设备的QPrinter；
2、弹出打印对话框，QPrintDialog，允许用户选择打印机，设置属性等；
3、创建一个QPrinter的QPainter；
4、用QPainter绘制一页；
5、调用QPrinter::newPage()，然后绘制下一页；
6、重复步骤4，5，直到打印完所有页。
在Windows和Mac OS X平台，QPrinter使用系统的打印驱动程序。在Unix上，QPrinter生成脚本并把脚本发送给lp或者lpr（或者发送给程序，打印程序有函数QPrinter::setPrintProgram()）。调用QPrinter::setOutputFormat (QPrinter::PdfFormat)QPrinter也可以生成PDF文件。
Figure 8.12. Printing a QImage

 
首先看一个简单的例子，打印一个QImage到一页纸上。
void PrintWindow::printImage(const QImage &image)
{
 QPrintDialog printDialog(&printer, this);
 if (printDialog.exec()) {
 QPainter painter(&printer);
 QRect rect = painter.viewport();
 QSize size = image.size();
 size.scale(rect.size(), Qt::KeepAspectRatio);
 painter.setViewport(rect.x(), rect.y(),
 size.width(), size.height());
 painter.setWindow(image.rect());
 painter.drawImage(0, 0, image);
 }
}
这里，我们假设了在PrintWindow类有一个QPrinter类型的成员变量printer。当然在printImage()函数的堆上我们也可以创建一个QPrinter，但是这样不能记录用户进行打印时的设置

创建QPrintDialog，调用exec()显示出来，如果用户点击了OK返回true，否则返回false。调用exec()后，QPrinter对象就可以使用了。（也可以不显示QPrintDialog，直接调用QPrinter的成员函数进行复制也可以）
然后，我们创建QPainter，绘图设备为QPrinter。设置窗口为所显示图形的矩形，视口也同样比例，然后在（0，0）绘制图像。
通常，QPainter的窗口自动进行了初始化，打印机和屏幕有着一致的分辨率（一英寸有72到100个点），使控件的打印代码能够重用。在上面的函数中，我们自己设置来QPainter的窗口。
在一页中进行打印很简单，但是，很多应用程序需要打印多页。这时我们一次打印一页，然后调用newPage()打印另一页。这里需要解决定一个问题是要确定一页打印多少内容。在Qt中有两种方法处理多页的打印文档：
1、我们可以把数据转换为HTML格式，使用QTextDocument描述他们，QTextDocument是Qt的多文本引擎。
2、手动进行分页
下面我们来分别看一下这两种方法。第一个例子，我们想打印一个花卉的指导：一列为花的名字，另一列为文本描述。每一条的文本格式存储为：“名称：描述”。例如：Miltonopsis santanae: A most dangerous orchid species.
由于每一种花卉的数据都可以用一个字符串表示，我们可以用QStringList表示所有花卉的数据。下面的代码为使用Qt的多文本引擎进行打印的例子：
void PrintWindow::printFlowerGuide(const QStringList &entries)
{
 QString html;
 foreach (QString entry, entries) {
 QStringList fields = entry.split(": ");
 QString title = Qt::escape(fields[0]);
 QString body = Qt::escape(fields[1]);
 html += "<table width=\"100%\" border=1 cellspacing=0>\n"
 "<tr><td bgcolor=\"lightgray\"><font size=\"+1\">"
 "<b><i>" + title + "</i></b></font>\n<tr><td>" + body
 + "\n</table>\n<br>\n";
 }
 printHtml(html);
}
首先把QStringList转换为HTML。每一种花卉为HTML表格中的一行，调用Qt::escapte()将特殊字符’&’，’>’，’<’等用相应的HTML字符表示（’amp’，’&gt’，’&lt’），然后调用printHtml()打印文本：
void PrintWindow::printHtml(const QString &html)
{
 QPrintDialog printDialog(&printer, this);
 if (printDialog.exec()) {
 QPainter painter(&printer);
 QTextDocument textDocument;
 textDocument.setHtml(html);
 textDocument.print(&printer);
 }
}
函数printHtml()弹出QPrintDialog对话框，负责打印一个HTML文档。这些代码可以在所有Qt的应用程序中打印任意HTML文档。
Figure 8.13. Printing a flower guide using QTextdocument

 
目前，把文本转换为HTML文档用QTextDocument打印是最方便的一个方法。如果需要更多的设置，就需要我们自己进行页面布局和绘制。下面的方法就是用人工干预的方式打印花卉指南。首先看一下printFlowerGuide()函数：
void PrintWindow::printFlowerGuide(const QStringList &entries)
{
 QPrintDialog printDialog(&printer, this);
 if (printDialog.exec()) {

 QPainter painter(&printer);
 QList<QStringList> pages;
 paginate(&painter, &pages, entries);
 printPages(&painter, pages);
 }
}
在创建QPainter，设置好打印机以后，调用函数paginate()确定那些项目在那一页。执行这个函数的结果是得到一个QStringList的列表，每一个QStringList在一页里显示，把这个结果传递给printPages()进行打印。
例如：需要打印的花卉指南有6个条目：A,B,C,D,E,F。其中A和B在第一页，C,D,E打印在第二页，F在第三页打印。
void PrintWindow::paginate(QPainter *painter, QList<QStringList> *pages,
 const QStringList &entries)
{
 QStringList currentPage;
 int pageHeight = painter->window().height() - 2 * LargeGap;
 int y = 0;
 foreach (QString entry, entries) {
 int height = entryHeight(painter, entry);
 if (y + height > pageHeight && !currentPage.empty()) {
 pages->append(currentPage);
 currentPage.clear();
 y = 0;
 }
 currentPage.append(entry);
 y += height + MediumGap;
 }
 if (!currentPage.empty())
 pages->append(currentPage);
}
函数paginate()把花会指南条目分页。根据entryHeight()计算每一个条目的高度。同时考虑页面顶端和底端的垂直距离LargeGap。
遍历所有的条目，如果这个条目可以放在当前页，就把这个条目放到当前页的列表里面。当前页排满后，把当前页放到页的列表中，开始新的一页。
int PrintWindow::entryHeight(QPainter *painter, const QString &entry)
{
 QStringList fields = entry.split(": ");
 QString title = fields[0];
 QString body = fields[1];

 int textWidth = painter->window().width() - 2 * SmallGap;
 int maxHeight = painter->window().height();
 painter->setFont(titleFont);
 QRect titleRect = painter->boundingRect(0, 0, textWidth, maxHeight,
 Qt::TextWordWrap, title);
 painter->setFont(bodyFont);
 QRect bodyRect = painter->boundingRect(0, 0, textWidth, maxHeight,
 Qt::TextWordWrap, body);
 return titleRect.height() + bodyRect.height() + 4 * SmallGap;
}
函数entryHeight()根据QPainter::boundingRect()计算每一个条目的垂直距离，图8.4表明了条目的布局和SmallGap还MediumGap的含义：

The enTRyHeight() function uses QPainter::boundingRect() to compute the vertical space needed by one entry. Figure 8.14 shows the layout of a flower entry and the meaning of the SmallGap and MediumGap constants.
Figure 8.14. A flower entry's layout


void PrintWindow::printPages(QPainter *painter,
 const QList<QStringList> &pages)
{
 int firstPage = printer.fromPage() - 1;
 if (firstPage >= pages.size())
 return;
 if (firstPage == -1)
 firstPage = 0;
 int lastPage = printer.toPage() - 1;
 if (lastPage == -1 || lastPage >= pages.size())
 lastPage = pages.size() - 1;
 int numPages = lastPage - firstPage + 1;
 for (int i = 0; i < printer.numCopies(); ++i) {
 for (int j = 0; j < numPages; ++j) {
 if (i != 0 || j != 0)
 printer.newPage();
 int index;
 if (printer.pageOrder() == QPrinter::FirstPageFirst) {
 index = firstPage + j;
 } else {

 index = lastPage - j;
 }
 printPage(painter, pages[index], index + 1);
 }
 }
}
函数printPages()的作用是调用printPage()按照顺序和打印份数打印每一页。通过QPrintDialog，用户可能需要打印多份，设置了打印范围，或者要求逆序打印。我们需要在程序中考虑这些需求
首先确定打印范围。QPrinter::fromPage()和toPage()返回用户选择的页面范围。如果没有选择，返回为0。我们进行了减1操作是因为我们的页面索引是从0开始的。如果用户没有选定范围，则打印全部，firstPage和lastPage包含量所有的页面。
然后我们打印每一页。最外层循环为用户设定的打印的份数。对于那些支持多份打印的打印机，QPrinter::numCopies()总是返回1。如果打印机驱动程序不支持多份打印，numCopies()返回到是用户指定的打印份数，有应用程序实现多份打印。（在这一节的QImage例子中，为了简单起见，我们没有考虑多份打印。）
Figure 8.15. Printing a flower guide using QPainter

内层循环遍历打印的页数。如果页数不是第一页，调用newPage()清楚原来的页面开始填充新页面。调用printPage()打印每一页。
void PrintWindow::printPage(QPainter *painter,
 const QStringList &entries, int pageNumber)
{
 painter->save();
 painter->translate(0, LargeGap);
 foreach (QString entry, entries) {
 QStringList fields = entry.split(": ");
 QString title = fields[0];
 QString body = fields[1];
 printBox(painter, title, titleFont, Qt::lightGray);
 printBox(painter, body, bodyFont, Qt::white);
 painter->translate(0, MediumGap);
 }
 painter->restore();
 painter->setFont(footerFont);
 painter->drawText(painter->window(),
 Qt::AlignHCenter | Qt::AlignBottom,
 QString::number(pageNumber));
}
函数printPage()打印页面中的每一个条目。首先用printBox()打印标题，然后用printBox()打印描述。在每一页的底端打印页码。
Figure 8.16. The flower guide's page layout


void PrintWindow::printBox(QPainter *painter, const QString &str,
 const QFont &font, const QBrush &brush)
{
 painter->setFont(font);
 int boxWidth = painter->window().width();
 int textWidth = boxWidth - 2 * SmallGap;
 int maxHeight = painter->window().height();
 QRect textRect = painter->boundingRect(SmallGap, SmallGap,
 textWidth, maxHeight,
 Qt::TextWordWrap, str);
 int boxHeight = textRect.height() + 2 * SmallGap;
 painter->setPen(QPen(Qt::black, 2, Qt::SolidLine));
 painter->setBrush(brush);
 painter->drawRect(0, 0, boxWidth, boxHeight);
 painter->drawText(textRect, Qt::TextWordWrap, str);
 painter->translate(0, boxHeight);
}
printBox()首先绘制一个矩形框，然后在矩形框中绘制文本。
```
##用OpenGL绘图
```java
OpenGL是绘制2D和3D模型的标准API。在OpenGL基础上，Qt可以使用QtOpenGL模块绘制3D图形。本节假设您已经熟悉OpenGL。如果对OpenGL不了解，可以浏览http://www.opengl.org/。
在Qt应用程序中使用OpenGL绘图非常简单：我们需要从QGLWidget继承自己的控件类，实现一些虚函数，连接到QtOpenGL和OpenGL库。因为QGLWidget从QWidget继承，我们以前学习的控件内容仍然适用。主要区别是我们使用OpenGL函数绘图而不是使用QPainter。
为了说明OpenGL的工作法方式，我们查看图8.17所示的四面体程序。这个程序显示了一个3D的四面体，每一个面都由不同的颜色显示。用户可以通过鼠标点击或者托拽进行旋转。双击一个面，会弹出QColorDialog，选择一个其他的颜色。
Figure 8.17. The Tetrahedron application


class Tetrahedron : public QGLWidget
{
 Q_OBJECT
public:
 Tetrahedron(QWidget *parent = 0);
protected:
 void initializeGL();
 void resizeGL(int width, int height);
 void paintGL();
 void mousePressEvent(QMouseEvent *event);
 void mouseMoveEvent(QMouseEvent *event);
 void mouseDoubleClickEvent(QMouseEvent *event);
private:
 void draw();
 int faceAtPosition(const QPoint &pos);
 GLfloat rotationX;
 GLfloat rotationY;
 GLfloat rotationZ;
 QColor faceColors[4];
 QPoint lastPos;
};
类Tetrahedron继承自QGLWidget，函数initializeGL()，resizeGL()和paintGL()是从QGLWidget继承的虚函数。鼠标事件的处理函数是从QWidget继承。

Tetrahedron::Tetrahedron(QWidget *parent)
 : QGLWidget(parent)
{
 setFormat(QGLFormat(QGL::DoubleBuffer | QGL::DepthBuffer));
 rotationX = -21.0;
 rotationY = -57.0;
 rotationZ = 0.0;
 faceColors[0] = Qt::red;
 faceColors[1] = Qt::green;
 faceColors[2] = Qt::blue;
 faceColors[3] = Qt::yellow;
}
在构造函数中，调用QGLWidget::setFormat()确定OpenGL的显示方式。然后初始化类的私有函数。
void Tetrahedron::initializeGL()
{
 qglClearColor(Qt::black);
 glShadeModel(GL_FLAT);
 glEnable(GL_DEPTH_TEST);
 glEnable(GL_CULL_FACE);
}
函数initializeGL()在paintGL()之前调用，且只调用一次，在这里可以设置OpenGL的显示内容，定义显示列表或者其他初始化操作。
其中qglClearColor()是QGLWidget的函数，其他函数都是OpenGL标准函数。如果全部遵循OpenGL库，可以调用RGBA格式的glClearColor()函数和颜色索引函数glClearIndex()。
void Tetrahedron::resizeGL(int width, int height)
{
 glViewport(0, 0, width, height);
 glMatrixMode(GL_PROJECTION);
 glLoadIdentity();
 GLfloat x = GLfloat(width) / height;
 glFrustum(-x, x, -1.0, 1.0, 4.0, 15.0);
 glMatrixMode(GL_MODELVIEW);
}
函数resizeGL()在paintGL()之前开始调用，在任何时候只要控件大小改变，都会调用这个函数。在这个函数中可以设置OpenGL的视口，投影和其他与控件大小有关的设置。
void Tetrahedron::paintGL()
{
 glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
 draw();
}

函数paintGL()在控件需要重新绘制时调用，和QWidget控件的paintEvent()函数相似，不同的地方是绘制openGL控件时，使用OpenGL函数。实际的绘制由私有函数draw()实现。
void Tetrahedron::draw()
{
 static const GLfloat P1[3] = { 0.0, -1.0, +2.0 };
 static const GLfloat P2[3] = { +1.73205081, -1.0, -1.0 };
 static const GLfloat P3[3] = { -1.73205081, -1.0, -1.0 };
 static const GLfloat P4[3] = { 0.0, +2.0, 0.0 };
 static const GLfloat * const coords[4][3] = {
 { P1, P2, P3 }, { P1, P3, P4 }, { P1, P4, P2 }, { P2, P4, P3 }
 };
 glMatrixMode(GL_MODELVIEW);
 glLoadIdentity();
 glTranslatef(0.0, 0.0, -10.0);
 glRotatef(rotationX, 1.0, 0.0, 0.0);
 glRotatef(rotationY, 0.0, 1.0, 0.0);
 glRotatef(rotationZ, 0.0, 0.0, 1.0);
 for (int i = 0; i < 4; ++i) {
 glLoadName(i);
 glBegin(GL_TRIANGLES);
 qglColor(faceColors[i]);
 for (int j = 0; j < 3; ++j) {
 glVertex3f(coords[i][j][0], coords[i][j][1],
 coords[i][j][2]);
 }
 glEnd();
 }
}
在函数draw()中，我们参照x，y，z的坐标和faceColor中的颜色，绘制了这个四面体。除了glColor()，其他所有的函数都是调用OpenGL库。我们可以根据OpenGL模式使用glColor3d()或者glIndex()代替
void Tetrahedron::mousePressEvent(QMouseEvent *event)
{
 lastPos = event->pos();
}
void Tetrahedron::mouseMoveEvent(QMouseEvent *event)
{
 GLfloat dx = GLfloat(event->x() - lastPos.x()) / width();
 GLfloat dy = GLfloat(event->y() - lastPos.y()) / height();
 if (event->buttons() & Qt::LeftButton) {
 rotationX += 180 * dy;
 rotationY += 180 * dx;
 updateGL();
 } else if (event->buttons() & Qt::RightButton) {
 rotationX += 180 * dy;
 rotationZ += 180 * dx;
 updateGL();
 }
 lastPos = event->pos();
}

函数mousePressEvent()和mouseMoveEvent()是对QWidget类的重写，使用户通过鼠标点击或者拖动实现旋转。点击鼠标左键则沿x轴和y轴方向旋转，点击右键沿x轴和z轴旋转。
在修改了rotationX变量，rotationY变量或者rotationZ变量后，调用updateGL()重新绘制控件。
void Tetrahedron::mouseDoubleClickEvent(QMouseEvent *event)
{
 int face = faceAtPosition(event->pos());
 if (face != -1) {
 QColor color = QColorDialog::getColor(faceColors[face], this);
 if (color.isValid()) {
 faceColors[face] = color;
 updateGL();
 }
 }
}
函数mouseDoubleClickEvent()重写了QWidget的同名函数，允许用户双击控件设置四面体的一个面的颜色。私有函数faseAtPosition()得到鼠标双击位置所在四面体的那个面，如果双击了某一个面，调用QColorDialog::getColor()得到一个面的新的颜色。然后更新变量faceColors数组，调用updageGL()重新绘制控件。
int Tetrahedron::faceAtPosition(const QPoint &pos)
{
 const int MaxSize = 512;
 GLuint buffer[MaxSize];
 GLint viewport[4];
 glGetIntegerv(GL_VIEWPORT, viewport);
 glSelectBuffer(MaxSize, buffer);
 glRenderMode(GL_SELECT);
 glInitNames();
 glPushName(0);
 glMatrixMode(GL_PROJECTION);
 glPushMatrix();
 glLoadIdentity();
 gluPickMatrix(GLdouble(pos.x()), GLdouble(viewport[3] - pos.y()),
 5.0, 5.0, viewport);
 GLfloat x = GLfloat(width()) / height();
 glFrustum(-x, x, -1.0, 1.0, 4.0, 15.0);
 draw();
 glMatrixMode(GL_PROJECTION);
 glPopMatrix();
 if (!glRenderMode(GL_RENDER))
 return -1;
 return buffer[3];
}

函数faceAtPosition()返回控件上某一个位置所在的平面号，如果没有在平面上则返回－1。使用OpenGL实现代码有些复杂。实际上，我们用GL_SELECT模式绘制四面体，利用OpenGL的点获取功能，然后得到平面号。
下面是main.cpp的实现代码：
#include <QApplication>
#include <iostream>
#include "tetrahedron.h"
using namespace std;
int main(int argc, char *argv[])
{
 QApplication app(argc, argv);
 if (!QGLFormat::hasOpenGL()) {
 cerr << "This system has no OpenGL support" << endl;
 return 1;
 }
 Tetrahedron tetrahedron;
 tetrahedron.setWindowTitle(QObject::tr("Tetrahedron"));
 tetrahedron.resize(300, 300);
 tetrahedron.show();
 return app.exec();
}

如果用户的系统不支持OpenGL，在控制台上打印一条错误消息然后退出。
在.pro文件中，需要应用程序连接到QtOpenGL库：
QT += opengl

到现在，这个四面体的程序就全部完成了。如果想了解更多的QtOpenGL，可以查看参考文档中QGLWidget，QGLFormat，QGLContext和QGLPixelBuffer。
