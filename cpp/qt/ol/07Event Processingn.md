##7.1重写事件处理函数
```java

在Qt中，一个事件是QEvent的子类的对象。Qt能够处理上百种类型的事件，每一类型的事件由一个枚举值确定。例如，对鼠标点击事件，QEvent::type()返回的值为QEvent::MouseButtonPress。
很多情况下，一个QEvent对象不能保存有关事件的所有信息，例如，鼠标点击事件需要保存是左键还是右键触发了这个信息，还要知道事件发生时鼠标指针的位置，这些额外的信息储存在QEvent的子类QMouseEvent中。
Qt的对象通过QObject::event()得到有关事件的信息。QWidget::event()提供了很多普通类型的信息，实现了很多事件处理函数，例如mousePressEvent()，keyPressEvent()，paintEvent()等等。
在前面的章节中，我们已经在MainWindow类，IconEditor类，Plotter类中看到了很多事件处理函数，在QEvent参考文档中，还列举了很多类型的事件。我们还可以定义自己的事件，把事件分派出去。这里，我们讨论一下两种最常用的事件：键盘事件和时间事件。
重写函数keyPressEvent()和keyReleaseEvent()可以处理键盘事件。Plotter控件就重写了keyPressEvent()函数。通常，我们只需要重写keyPressEvent()，需要处理键盘释放事件的只有修改键（Ctrl, Shift, Alt）,而这些键的信息可以通过QKeyEvent::modifiers()得到。例如，如果我们重写了控件CodeEditor控件的KeyPressEvent()函数，区分Home键和Ctrl+Home键：
void CodeEditor::keyPressEvent(QKeyEvent *event)
{
 switch (event->key()) {
 case Qt::Key_Home:
 if (event->modifiers() & Qt::ControlModifier) {
 goToBeginningOfDocument();
 } else {
 goToBeginningOfLine();
 }
 break;
 case Qt::Key_End:
 ...
 default:
 QWidget::keyPressEvent(event);
 }
}
Tab键和Backtab(Shift+Tab)键很特殊，它们是在控件调用keyPressEvent()之前，由QWidget::event()处理的，这两个键的作用是把输入焦点转到前一控件或者下一个控件上，在CodeEditor中，希望Tab键的作用是缩进，可以这样重写event()：
bool CodeEditor::event(QEvent *event)
{
 if (event->type() == QEvent::KeyPress) {
 QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
 if (keyEvent->key() == Qt::Key_Tab) {
 insertAtCurrentPosition('\t');
 return true;
 }
 }
 return QWidget::event(event);
}
如果这个事件是一个键盘敲击事件，我们把QEvent对象转换成QKeyEvent，然后确定是那个键敲击了，如果是Tab键，进行处理后返回true，通知Qt我们已经对事件进行了处理。如果返回false，Qt还会把这个事件交给基类控件处理。

响应键盘事件的更好的方法是使用QAction。例如，goToBeginningOfLine()和goToBeginningOfDocument()是CodeEditor的两个公有槽函数，CodeEditor是MainWindow的中央控件，下面的代码实现了键盘和槽函数的绑定：
MainWindow::MainWindow()
{
 editor = new CodeEditor;
 setCentralWidget(editor);
 goToBeginningOfLineAction =
 new QAction(tr("Go to Beginning of Line"), this);
 goToBeginningOfLineAction->setShortcut(tr("Home"));
 connect(goToBeginningOfLineAction, SIGNAL(activated()),
 editor, SLOT(goToBeginningOfLine()));
 goToBeginningOfDocumentAction =
 new QAction(tr("Go to Beginning of Document"), this);
 goToBeginningOfDocumentAction->setShortcut(tr("Ctrl+Home"));
 connect(goToBeginningOfDocumentAction, SIGNAL(activated()),
 editor, SLOT(goToBeginningOfDocument()));
 ...
}
这样可以很容易把一个键盘敲击的命令加入到菜单或者工具条中。如果命令没有出现在用户界面中，可用用QShortcut对象代替QAction对象，在QAction内部就是使用这个类实现键盘的绑定。

通常情况下，只要窗口中有激活的控件，控件上用QAction和QShortcut设置的键盘绑定都是可用的。绑定的键可用QAction::setShortcutContext()或者QShortcur::setContext()进行修改。

另一个常用的事件类型是时间事件。其他事件都是由用户的某种活动引发的，而时间事件则使程序按照一定的时间间隔执行特定的任务。时间事件一般用来使光标闪烁，或者播放动画，或者只是绘制显示界面或者控件。
为了介绍时间事件，我们将实现一个Ticker控件。这个控件显示一条标语，每隔30毫秒钟向左移动一个象素。如果控件比标语要宽，标语的文本重复的显示在控件上，填满整个控件。
Figure 7.1. The Ticker widget

 
头文件如下：
#ifndef TICKER_H
#define TICKER_H
#include <QWidget>
class Ticker : public QWidget
{
 Q_OBJECT
 Q_PROPERTY(QString text READ text WRITE setText)
public:
 Ticker(QWidget *parent = 0);
 void setText(const QString &newText);
 QString text() const { return myText; }
 QSize sizeHint() const;
protected:
 void paintEvent(QPaintEvent *event);
 void timerEvent(QTimerEvent *event);
 void showEvent(QShowEvent *event);
 void hideEvent(QHideEvent *event);
private:
 QString myText;
 int offset;
 int myTimerId;
};
#endif
在头文件中，我们实现了Ticker的四个事件处理函数，其中三个timeEvent()，showEvent()和hideEvent()是我们以前没有见过的。

下面是实现文件：
#include <QtGui>
#include "ticker.h"
Ticker::Ticker(QWidget *parent)
 : QWidget(parent)
{
 offset = 0;
 myTimerId = 0;
}
在构造函数中，设置offset为0，这个变量是文本要显示的x坐标值。时间ID总是非0的，这里设置myTimerId为0说明我们还没有启动任何时间。

void Ticker::setText(const QString &newText)
{
 myText = newText;
 update();
 updateGeometry();
}
函数setText()设置要显示的文本。调用update()引发绘制事件重新显示文本，updateGeometry()通知布局管理器改变控件的大小。

QSize Ticker::sizeHint() const
{
 return fontMetrics().size(0, text());
}
函数sizeHint()返回的是控件在不同文本时完整显示所需的尺寸。QWidget::fontMetrics()返回一个QFontMetrics对象，得到控件所用的字体的信息。在这里我们需要得到的是文本的大小。（在QFontMetrics::size()中，第一个参数是一个标识，对字符串来讲并不需要，所有赋了0值）。

void Ticker::paintEvent(QPaintEvent * /* event */)
{
 QPainter painter(this);
 int textWidth = fontMetrics().width(text());
 if (textWidth < 1)
 return;
 int x = -offset;
 while (x < width()) {
 painter.drawText(x, 0, textWidth, height(),
 Qt::AlignLeft | Qt::AlignVCenter, text());
 x += textWidth;
 }
}

函数paintEvent()使用QPainter::drawText()绘制文本。调用fontMetrics()得到文本所需要的水平空间，然后多次绘制文本，直至填满整个控件。

void Ticker::showEvent(QShowEvent * /* event */)
{
 myTimerId = startTimer(30);
}
showEvent()启动了一个计时器。调用QObject::startTimer()返回一个ID值，这个ID值可以帮助我们识别这个计时器。QObject能够支持多个独立的不同的时间间隔的计时器。调用startTimer()以后，Qt大约每30毫秒产生一个事件，时间的准确与否取决于不同的操作系统。
我们也可以在Ticker的构造函数中调用startTimer()。但是在控件可见以后再启动，能够节省一些资源。

void Ticker::timerEvent(QTimerEvent *event)
{
 if (event->timerId() == myTimerId) {
 ++offset;
 if (offset >= fontMetrics().width(text()))
 offset = 0;
 scroll(-1, 0);
 } else {
 QWidget::timerEvent(event);
 }
}
函数timerEvent()由系统以一定间隔进行调用的。把offset增加1来模仿文字的移动，增加到标语的宽度时文字的宽度是重新设置为0。然后调用scroll()把控件向左滚动一个象素。也可以调用update()，但是scroll()更加高效，它对可见的象素进行移动，只是对需要新绘制的地方调用绘制事件（在这个例子中，只是一个象素宽的区域）。
如果计时器不是我们需要处理的，则把它传递给基类。

void Ticker::hideEvent(QHideEvent * /* event */)
{
 killTimer(myTimerId);
}
在hideEvent()中，调用QObject::killTimer()停止计时器。

时间事件的优先级很低，如果需要多个计时器，那么跟踪每一个计时器的ID是很费时的。这种情况下，较好的方法是为每一个计时器创建一个QTimer对象。在每一个时间间隔内，QTimer发出一个timeout()信号。QTimer还支持一次性计时器（只发出一次timeout()信号的计时器）。
```
##7.2安装事件过滤器
```java
Qt的事件模型一个强大的功能是一个QObject对象能够监视发送其他QObject对象的事件，在事件到达之前对其进行处理。
假设我们有一个CustomerInfoDialog控件，由一些QLineEdit控件组成。我们希望使用Space键得到下一个QLineEdit的输入焦点。一个最直接的方法是继承QLineEdit重写keyPressEvent()函数，当点击了Space键时，调用focusNextChild()：
void MyLineEdit::keyPressEvent(QKeyEvent *event)
{
 if (event->key() == Qt::Key_Space) {
 focusNextChild();
 } else {
 QLineEdit::keyPressEvent(event);
 }
}
这个方法有一个最大的缺点：如果我们在窗体中使用了很多不同类型的控件（QComboBox，QSpinBox等等），我们也要继承这些控件，重写它们的keyPressEvent()。一个更好的解决方法是让CustomerInfoDialog监视其子控件的键盘事件，在监视代码处实现以上功能。这就是事件过滤的方法。实现一个事件过滤包括两个步骤：
1. 在目标对象上调用installEventFilter()，注册监视对象。
2. 在监视对象的eventFilter()函数中处理目标对象的事件。
注册监视对象的位置是在CustomerInfoDialog的构造函数中：
CustomerInfoDialog::CustomerInfoDialog(QWidget *parent)
 : QDialog(parent)
{
 ...
 firstNameEdit->installEventFilter(this);
 lastNameEdit->installEventFilter(this);
 cityEdit->installEventFilter(this);
 phoneNumberEdit->installEventFilter(this);
}
事件过滤器注册后，发送到firstNameEdit，lastNameEdit，cityEdit，phoneNumberEdit控件的事件首先到达CustomerInfoDialog::eventFilter()函数，然后在到达最终的目的地。
下面是eventFilter()函数的代码：
bool CustomerInfoDialog::eventFilter(QObject *target, QEvent *event)
{
 if (target == firstNameEdit || target == lastNameEdit
 || target == cityEdit || target == phoneNumberEdit) {
 if (event->type() == QEvent::KeyPress) {
 QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
 if (keyEvent->key() == Qt::Key_Space) {
 focusNextChild();
 return true;
 }
 }
 }
 return QDialog::eventFilter(target, event);
}
首先，我们看是目标控件是否为QLineEdit，如果事件为键盘事件，把QEvent转换为QKeyEvent，确定被敲击的键。如果为Space键，调用focusNextChild()，把焦点交给下一个控件，返回true通知Qt已经处理了这个事件，如果返回false，Qt将会把事件传递给目标控件，把一个空格字符插入到QLineEdit中。
如果目标控件不是QLineEdit，或者事件不是Space敲击事件，把控制权交给基类QDialog的eventFilter()。目标控件也可以是基类QDialog正在监视的控件。（在Qt4.1中，QDialog没有监视的控件，但是Qt的其他控件类，如QScrollArea，监视一些它们的子控件）
Qt的事件处理有5中级别：
1. 重写控件的事件处理函数：如重写keyPressEvent()，mousePressEvent()和paintEvent()，这是最常用的事件处理方法，我们已经看到过很多这样的例子了。
2. 重写QObject::event()，在事件到达事件处理函数时处理它。在需要改变Tab键的惯用法时这样做。也可以处理那些没有特定事件处理函数的比较少见的事件类型（例如，QEvent::HoverEnter）。我们重写event()时，必须要调用基类的event()，由基类处理我们不需要处理的那些情况。
3. 给QObject对象安装事件过滤器：对象用installEventFilter()后，所有达到目标控件的事件都首先到达监视对象的eventFilter()函数。如果一个对象有多个事件过滤器，过滤器按顺序激活，先到达最近安装的监视对象，最后到达最先安装的监视对象。
4. 给QApplication安装事件过滤器，如果qApp（唯一的QApplication对象）安装了事件过滤器，程序中所有对象的事件都要送到eventFilter()函数中。这个方法在调试的时候非常有用，在处理非活动状态控件的鼠标事件时这个方法也很常用。
5. 继承QApplication，重写notify()。Qt调用QApplication::nofity()来发送事件。重写这个函数是在其他事件过滤器处理事件前得到所有事件的唯一方法。通常事件过滤器是最有用的，因为在同一时间，可以有任意数量的事件过滤器，但是notify()函数只有一个。
许多事件类型，包括鼠标，键盘事件，是能够传播的。如果事件在到达目标对象的途中或者由目标对象处理掉，事件处理的过程会重新开始，不同的是这时的目标对象是原目标对象的父控件。这样从父控件再到父控件，知道有控件处理这个事件或者到达了最顶级的那个控件。
图7.2显示了一个键盘事件在一个对话框中从子控件到父控件的传播过程。当用户敲击一个键盘，时间首先发送到有焦点的控件上（这个例子中是QCheckBox）。如果QCheckBox没有处理这个事件，Qt把事件发送到QGroupBox中，如果仍然没有处理，则最后发送到QDialog中。
Figure 7.2. Event propagation in a dialog
```
##7.3系统繁忙时的响应
```java
当我们调用QApplication::exec()时，Qt就开始了事件循环。启动时，Qt发出显示和绘制事件，把控件显示出来。然后，事件循环就开始了，不停检查是否有事件发生，然后把事件分派到程序中的QObject对象。
一个事件正在处理时，其他的事件已经产生并加入到Qt的事件队列中，如果我们在处理某一个事件时花费了很多事件，这期间用户界面就不会有任何响应。例如，在程序保存文件时，窗口产生的事件就不会处理，只有在保存结束后才能处理。在保存的过程中，应用程序也不会处理窗口的绘制事件。
解决这个问题的方法是多线程：一个线程处理用户界面，另一个线程进行文件保存或者其他耗时的操作。这样，程序的用户界面就会在文件保存期间保持响应。在第18章会介绍这种方法。
还有一个简单的方法是在保存文件的过程中多次调用QApplication::processEvents()。调用时Qt就会处理暂停的事件，然后返回继续保存文件。其实，QApplication::exec()也是一个调用processEvents()的while循环。下面的例子是Spreadsheet在保存文件时用processEvents()响应用户界面：
bool Spreadsheet::writeFile(const QString &fileName)
{
 QFile file(fileName);
 ...
 for (int row = 0; row < RowCount; ++row) {
 for (int column = 0; column < ColumnCount; ++column) {
 QString str = formula(row, column);
 if (!str.isEmpty())
 out << quint16(row) << quint16(column) << str;
 }
 qApp->processEvents();
 }
 return true;
}
但是这样做有一个危险，如果用户在保存文件期间关闭了主窗口，或者又点击了一次File|Save菜单，很容易造成死循环。解决的方法是把代码qApp->processEvents()用qApp->processEvents(QEventLoop::ExcludeUserInputEvents);代替，这样，Qt就会不处理键盘和鼠标事件。
应用程序在进行长时间的操作时，经常使用QProgressDialog，提示用户正在进行的操作的完成情况。QProgressDialog还提供了一个Cancel按钮，允许用户取消当前的操作。下面的代码是Spreadsheet保存文件时使用QProgressDialog的代码：
bool Spreadsheet::writeFile(const QString &fileName)
{
 QFile file(fileName);
 ...
 QProgressDialog progress(this);
 progress.setLabelText(tr("Saving %1").arg(fileName));
 progress.setRange(0, RowCount);
 progress.setModal(true);
 for (int row = 0; row < RowCount; ++row) {
 progress.setValue(row);
 qApp->processEvents();
 if (progress.wasCanceled()) {
 file.remove();
 return false;
 }
 for (int column = 0; column < ColumnCount; ++column) {
 QString str = formula(row, column);
 if (!str.isEmpty())
 out << quint16(row) << quint16(column) << str;
 }
 }
 return true;
}
首先，创建一个QProgressDialog，设置NumRows做为步骤的总数。然后，保存一行以后，调用setValue()更新进度条的状态。QProgressDialog根据当前步骤数和总步骤数自动计算完成的百分比。调用QApplication::processEvents()处理可能发生的绘制事件，用户点击事件，或者键盘事件，如果用户点击了Cancel按钮，则取消保存操作，删除正在保存的文件。

我们没有调用QProgressDialog的show()函数，因为QProgressDialog会自己处理。如果需要保存的文件很小，所需时间很短，QProgressDialog能够发觉这个情况，不显示进度条。

除了使用多线程和QProgressDialog，还有一种完全不同的方法处理这种耗时较长的操作：在程序空闲时进行这类操作，而不是等待用户的请求才做。但是程序空闲的时间无法预计，这种方法的条件是所进行的操作能够安全中止和继续。具体实现是，启动一个0毫秒的计时器。只要程序中没有其他须处理的事件，这个事件就会触发。下面的timeEvent()函数就是这个方法的实现：
void Spreadsheet::timerEvent(QTimerEvent *event)
{
 if (event->timerId() == myTimerId) {
 while (step < MaxStep && !qApp->hasPendingEvents()) {
 performStep(step);
 ++step;
 }
 } else {
 QTableWidget::timerEvent(event);
 }
}

如果hasPendingEvents()返回true，暂停操作，让Qt控制程序运行。当Qt没有需要处理的事件时，操作继续。

```
