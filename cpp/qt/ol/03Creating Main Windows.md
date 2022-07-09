##3.1继承
```java
一个应用程序的主窗口要从QMainWindow继承。我们在第二章看到的创建对话框的方法可以用来创建主窗口，QDialog和QMainWindow都是继承自QWidget类。
主窗口可用Qt Designer创建。但是在这一章，我们使用c++代码实现。如果你喜欢使用可视化的工具，可以参考在线手册“Creating Main Windows in Qt Designer”。
SpreadSheet应用程序的主窗口类定义文件和实现文件分别在mainwindow.h和mainwindow.cpp中，首先看头文件：
#ifndef MAINWINDOW_H
#define MAIhNWINDOW_H
#include <QMainWindow>
class QAction;
class QLabel;
class FindDialog;
class Spreadsheet;
class MainWindow : public QMainWindow
{
 Q_OBJECT
public:
 MainWindow();
protected:
 void closeEvent(QCloseEvent *event);
private slots:
 void newFile();
 void open();
 bool save();
 bool saveAs();
 void find();
 void goToCell();
 void sort();
void about();
void openRecentFile();
void updateStatusBar();
void spreadsheetModified();
private:
void createActions();
 void createMenus();
 void createContextMenu();
 void createToolBars();
 void createStatusBar();
 void readSettings();
 void writeSettings();
 bool okToContinue();
 bool loadFile(const QString &fileName);
 bool saveFile(const QString &fileName);
 void setCurrentFile(const QString &fileName);
 void updateRecentFileActions();
 QString strippedName(const QString &fullFileName);
 Spreadsheet *spreadsheet;
 FindDialog *findDialog;
 QLabel *locationLabel;
 QLabel *formulaLabel;
 QStringList recentFiles;
 QString curFile;
 enum { MaxRecentFiles = 5 };
 QAction *recentFileActions[MaxRecentFiles];
 QAction *separatorAction;
 QMenu *fileMenu;
 QMenu *editMenu;
 
 QToolBar *fileToolBar;
 QToolBar *editToolBar;
 QAction *newAction;
 QAction *openAction;
 
 QAction *aboutQtAction;
};
#endif

我们定义MainWindow类继承自QMainWindow。因为它有自己的信号和槽，所以声明了Q_OBJECT宏。
closeEvent()是QWidget的虚函数，当用户关闭窗口时自动调用。在MainWindow中它被重新实现，这样我们就可以提出用户一些常见的问题，如：保存所作的改变？，提示用户存盘。
有些菜单项，如File|New，Help|About等被声明为MainWindow的私有的相应函数。多数的槽函数返回值为void，但是save()和saveAs()返回的值为bool型。当一个槽函数由信号引发时它的返回值被忽略，但是如果槽函数做为普通函数调用，这个返回值就可以象其他普通函数一样被得到。
在这个类中还声明了很多其他的私有槽函数和私有函数实现用户界面的功能。除此之外还有很多私有变量，这些在使用的时候会解释。
下面来看源文件代码：
#include <QtGui>
#include "finddialog.h"
#include "gotocelldialog.h"
#include "mainwindow.h"
#include "sortdialog.h"
#include "spreadsheet.h"
MainWindow::MainWindow()
{
 spreadsheet = new Spreadsheet;
 setCentralWidget(spreadsheet);
 createActions();
 createMenus();
 createContextMenu();
 createToolBars();
 createStatusBar();
 readSettings();
 findDialog = 0;
 setWindowIcon(QIcon(":/images/icon.png"));
 setCurrentFile("");
}
在包含文件中由<QtGUI>，这包含了我们在这个类中使用的很多Qt类。其他是第二章中定义的头文件，这里也使用了。
在构造函数中，我们开始创建SpreadSheet控件，并把这个控件做为主窗口的中心控件。这个控件占据主窗口的中间部分。SpreadSheet是一个QTableWidget控件，具有一些简单的列表功能，将会在第四章实现。
然后我们调用createActions()，createMenus()，createContext-Menu()，createToolBars()和createStatusBar()创建主窗口的其他部分。readSettings()读取程序保存在磁盘上的一些设置。
我们把findDialog指针为空，当MainWindow::find()第一次被调时，将会创建一个FindDialog对象。
最后，我们设置窗口的图标为icon.png。Qt支持多种格式的图片文件，包括BMP, GIF, JPEG, PNG, PNM, XBM, XPM 。在QWidget::setWindowIcon()中设置的图标显示在程序主窗口的左上角。不过，Qt没有提供一个平台无关的程序的桌面图标。相关平台的处理方式可参考http://doc.trolltech.com/4.1/appicon.html.中说明。
GUI程序通常会使用很多图片。提供图片的方式很多，主要有：
1、 把图片存储在文件中，程序运行时加载它们
2、 在源代码中包含XPM文件（这种文件是有效的c++文件）
3、 使用Qt提供的资源管理方案。
这里我们使用Qt提供的资源管理方案，因为它能够发在运行时方便的加载图片文件，并支持以上文件格式。这里假设图片文件保存在应用程序源代码目录的字母里images里面。
使用这个方案时，需要创建一个资源文件，并在.pro文件中添加这个资源文件的有关信息。在这个例子中，定义资源文件为spreadsheet.qrc，在.pro文件中加入如下信息：
RESOURCES = spreadsheet.qrc
在资源文件中使用了简单的XML格式：
<!DOCTYPE RCC><RCC version="1.0">
<qresource>
 <file>images/icon.png</file>
 ...
 <file>images/gotocell.png</file>
</qresource>
</RCC>
资源文件被编译到程序的可执行文件中，故它们不会丢失。使用资源时使用前缀：/。例如：/images/icon.png。除图片外，资源可以是任何格式的文件，这将在第12章里介绍。
```
##3.2创建菜单和工具条类
```java
很多GUI程序都有菜单，上下文菜单，工具条等。用户通过菜单浏览程序提供的所有功能。上下文菜单和工具条能够使用户快速得到平时频繁使用得功能。
Qt使用“行为”（action）这个概念提供菜单和工具条。一个“行为（action）”是一个可以加入任何菜单或者工具条的项目。用Qt创建菜单和工具条需要如下步骤
1、建立行为（action）
2、创建菜单，并使它与一个行为关联
3、创建工具条，并使它与一个行为关联

下面是SpreadSheet程序中createActions()函数得实现：
voidMainWindow::createActions()
{
newAction=newQAction(tr("&New"),this);
newAction->setIcon(QIcon(":/images/new.png"));
newAction->setShortcut(tr("Ctrl+N"));
newAction->setStatusTip(tr("Createanewspreadsheetfile"));
connect(newAction,SIGNAL(triggered()),this,SLOT(newFile()));
//其他相关action
for(inti=0;i<MaxRecentFiles;++i)
{
recentFileActions[i]=newQAction(this);
recentFileActions[i]->setVisible(false);
connect(recentFileActions[i],SIGNAL(triggered()),this,SLOT(openRecentFile()));
}

selectAllAction=newQAction(tr("&All"),this);
selectAllAction->setShortcut(tr("Ctrl+A"));
selectAllAction->setStatusTip(tr("Selectallthecellsinthe""spreadsheet"));
connect(selectAllAction,SIGNAL(triggered()),spreadsheet,SLOT(selectAll()));

showGridAction=newQAction(tr("&ShowGrid"),this);
showGridAction->setCheckable(true);
showGridAction->setChecked(spreadsheet->showGrid());
showGridAction->setStatusTip(tr("Showorhidethespreadsheet's""grid"));
connect(showGridAction,SIGNAL(toggled(bool)),spreadsheet,SLOT(setShowGrid(bool)));

aboutQtAction=newQAction(tr("About&Qt"),this);
aboutQtAction->setStatusTip(tr("ShowtheQtlibrary'sAboutbox"));

connect(aboutQtAction,SIGNAL(triggered()),qApp,SLOT(aboutQt()));
}

 
以第一个action为例：这个action为New，有一个加速键（N），一个父对象（主窗口），一个图标（new.jpg），一个快捷键（Ctrl+N），还有一个提示信息。我们连接这个action的triggered()信号和主窗口得私有槽函数newFile()，这个函数将在下一节实现。用户在选择了File|New菜单项，点击了New工具栏，或者在键盘敲了Ctrl+N时，newFile()被调用。
Open，Save，SaveAs这些行为和New行为相似，所以略去这个部分说明recentFileActions的实现。
recentFileActions是一个action数组。里面的action被隐藏起来并连接到openRecentFile()槽函数。以后我们会讨论这些最近使用的文件是怎么可见的和被使用的。
现在看看行为Options菜单里的ShowGrid。
ShowGrid是一个可选取的行为，菜单的旁边有一个选择的记号。在工具栏上这一项是个套索形式的工具条。当它被按下时，SpreadSheet组件显示一个网格。
ShowGrid和Auto_Recalculate是独立的行为。Qt的类QActionGroup也提供多选一的行为。
现在我们实现菜单函数createMenus() 
voidMainWindow::createMenus()
{
fileMenu=menuBar()->addMenu(tr("&File"));
fileMenu->addAction(newAction);
fileMenu->addAction(openAction);
fileMenu->addAction(saveAction);
fileMenu->addAction(saveAsAction);
separatorAction=fileMenu->addSeparator();
for(inti=0;i<MaxRecentFiles;++i)
fileMenu->addAction(recentFileActions[i]);
fileMenu->addSeparator();
fileMenu->addAction(exitAction);
editMenu=menuBar()->addMenu(tr("&Edit"));
editMenu->addAction(cutAction);
editMenu->addAction(copyAction);

editMenu->addAction(pasteAction);
editMenu->addAction(deleteAction);
selectSubMenu=editMenu->addMenu(tr("&Select"));
selectSubMenu->addAction(selectRowAction);
selectSubMenu->addAction(selectColumnAction);
selectSubMenu->addAction(selectAllAction);
editMenu->addSeparator();
editMenu->addAction(findAction);
editMenu->addAction(goToCellAction);

toolsMenu=menuBar()->addMenu(tr("&Tools"));
toolsMenu->addAction(recalculateAction);
toolsMenu->addAction(sortAction);
optionsMenu=menuBar()->addMenu(tr("&Options"));
optionsMenu->addAction(showGridAction);
optionsMenu->addAction(autoRecalcAction);
menuBar()->addSeparator();
helpMenu=menuBar()->addMenu(tr("&Help"));
helpMenu->addAction(aboutAction);
helpMenu->addAction(aboutQtAction);
}

在Qt中，菜单是类QMenu的实例。addMenu()函数创建一个带有文本的QMenu控件，把它添加的菜单条中。QMainWindow::menuBar()函数返回一个QMenuBar指针，当程序第一次调用menuBar()时，菜单条就被创建好了
我们首先新建了File菜单，给它添加了New，Open，Save，SaveAs行为。一个分割条（separator）把功能相近的菜单组合起来并和其他菜单分开。使用for循环添加recentFileActions行为数组，然后又添加了exitAction行为。
我们保存了一个separator的指针，是因为这样可以控制它是否可见，如果最近文件没有时，这个separator就隐藏起来。
相同的方式创建Edit，Option，Help等菜单。
上下文菜单实现createContextMenu()：

voidMainWindow::createContextMenu()
{
spreadsheet->addAction(cutAction);
spreadsheet->addAction(copyAction);
spreadsheet->addAction(pasteAction);
spreadsheet->setContextMenuPolicy(Qt::ActionsContextMenu);
}
工具条createToolbars()

voidMainWindow::createToolBars()
{
fileToolBar=addToolBar(tr("&File"));
fileToolBar->addAction(newAction);
fileToolBar->addAction(openAction);
fileToolBar->addAction(saveAction);
editToolBar=addToolBar(tr("&Edit"));
editToolBar->addAction(cutAction);
editToolBar->addAction(copyAction);
editToolBar->addAction(pasteAction);
editToolBar->addSeparator();
editToolBar->addAction(findAction);
editToolBar->addAction(goToCellAction);
}
```
#3.3创建工具条
```java
完成菜单和工具条后，我们开始创建SpreadSheet应用程序的状态条。
在通常情况下，状态条提示两条信息：当前的格子的位置，和当前格子的公式。状态条还能够根据情况显示程序当前的运行状态和其他临时的信息。
在MainWindow的构造函数中，调用createStatusBar()创建状态条。代码如下：
voidMainWindow::createStatusBar()
{
locationLabel=newQLabel("W999");
locationLabel->setAlignment(Qt::AlignHCenter);
locationLabel->setMinimumSize(locationLabel->sizeHint());
formulaLabel=newQLabel;
formulaLabel->setIndent(3);
statusBar()->addWidget(locationLabel);
statusBar()->addWidget(formulaLabel,1);
connect(spreadsheet,SIGNAL(currentCellChanged(int,int,int,int)),
this,SLOT(updateStatusBar()));
connect(spreadsheet,SIGNAL(modified()),
this,SLOT(spreadsheetModified()));
updateStatusBar();
}

QMainWindow::statusBar()函数返回状态条的指针（和QMainWindow::menuBar()一样，状态条在第一次调用这个函数的时候创建）。状态条的指示控件是QLable，根据程序的状态改变显示的信息。我们给formulaLabel设置了一个缩进，使它显示的信息离左边有一定的偏移。当QLabel控件加到状态条上时，它们的父对象就自动变成了状态条。
下图显示了状态条的两个文本框对控件的不同需求。格子的位置占用的控件较小，当窗口的大小改变时，其他多余的空间由formulaLabel占据，这是因为我们在代码中statusBar()->addWidget(formulaLabel, 1)，设置了formularLabel的托放因数为1。而locationLabel的托放因数为默认的0，这表明它的大小是固定的。

QStatusBar放置指示控件时，它首先查看控件的QWidget::sizeHint()得到控件的合适大小。然后托放那些可托放的控件填到其他可用的空间。一个控件的理想大小是控件自己根据它显示的内容决定的，当显示内容改变时，这个大小也会改变。为了避免频繁改变locationLabel的大小，我们设置它的最小值为它可能显示的最大的文本（“W199”），对齐方式为水平居中对齐（Qt::AlignHCenter）。
在函数的最后，我们连接Spreadsheet控件的信号到MainWindow的槽函数：updataStatusBar()和spreadsheetModified()。
voidMainWindow::updateStatusBar()
{
locationLabel->setText(spreadsheet->currentLocation());
formulaLabel->setText(spreadsheet->currentFormula());
}
updateStatusBar()更新位置和公式的显示。只要用户移动图标到一个新的格子这个函数就会被调用。在createStatusBar()的最后它做为普通函数调用初始化状态条的显示，这样做是因为最开始Spreadsheet不发送currentCellChanged()信号。

voidMainWindow::spreadsheetModified()
{
setWindowModified(true);
updateStatusBar();
}
spreadsheetModified()槽函数设置windowModified属性为true，用来更新窗口标题。然后调用updateStausBar()反映当前状态的变化。
```
##3.4实现文件菜单
```java
在这一节，我们实现与文件菜单有关的槽函数和相关的私有函数，以使文件菜单可以工作，同时管理最近打开文件列表。
voidMainWindow::newFile()

{

if(okToContinue()){

spreadsheet->clear();

setCurrentFile("");

}

}

newFile()槽函数在用户点击了File|New菜单或者工具条上的New按钮后调用。
okToContinue()是一个私有函数，在这里如果需要存盘，程序会询问用户“Do you want to save your changes ?（是否存盘提示）”，如果用户选择了Yes或者No，函数返回true，如果用户选择了Cancel，返回false。Spreadsheet::clear()函数清楚所有spreadsheet控件的格子和公式。setCurrentFile()也是一个私有函数，它更新窗口标题，重新设置curFile变量，更新最近打开的文件列表，为用户开始编辑没有名字的新文档做好准备。
boolMainWindow::okToContinue()

{

if(isWindowModified()){

intr=QMessageBox::warning(this,tr("Spreadsheet"),

tr("Thedocumenthasbeenmodified. "

"Doyouwanttosaveyourchanges?"),

QMessageBox::Yes|QMessageBox::Default,

QMessageBox::No,

QMessageBox::Cancel|QMessageBox::Escape);

if(r==QMessageBox::Yes){

returnsave();

}elseif(r==QMessageBox::Cancel){

returnfalse;

}

}

returntrue;

}
在okToContinue()函数中，检查windowModified属性的状态，如果为true，那么就会显示如下的消息框。这个消息框有Yes，No，和Cancel按钮。QMessageBox::Default说明Yes为默认的按钮，QMessageBox::Escape说明按键Esc和Cancel按钮等效

咋一看，QMessageBox::warning() 看起来有些复杂，实际是很简单明了的。
QMessageBox::warning(parent, title, message, button0, button1, ...);
QMessageBox还提供其他函数如：information()，question()和critical()，每一个函数都有他们自己特殊的显示图标：

槽函数open()相应菜单File|Open，它首先也是调用okToContinue()处理为保存的信息。然后使用QFileDialog::getOpenFileName()，这个函数弹出一个对话框，让用户选择一个文件的名字，如果用户选择了一个文件，那么函数返回文件的名字，如果用户点击了Cancel按钮，则返回一个空字符串。
voidMainWindow::open()
{

if(okToContinue()){

QStringfileName=QFileDialog::getOpenFileName(this,

tr("OpenSpreadsheet"),".",

tr("Spreadsheetfiles(*.sp)"));

if(!fileName.isEmpty())

loadFile(fileName);

}

}
QFileDialog::getOpenFileName()的第一个参数是它的父控件。父子关系对于对话框来说和其他控件有些不同，一个对话框总是显示为一个窗口，如果它有父控件，那么它一般显示在父控件的中上位置，A child dialog also shares its parent's taskbar entry.（怎么准确翻译那，好像是共享父控件的一些东西，taskbar）
第二个参数是对话框使用的标题。第三个参数是显示的初始目录，”.”表示的是程序的当前目录。
第四个参数用来说明文件过滤器，即确定文件类型。文件过滤器由一个描述性的文本和通配符格式组成。如果我们在spreadsheet程序中除了支持自定义的文件格式外，还支持了Comma-separated values 文件和Lotus 1-2-3文件，那么过滤器就要这样：
tr("Spreadsheet files (*.sp)\n"
 "Comma-separated values files (*.csv)\n"
 "Lotus 1-2-3 files (*.wk1 *.wks)")
loadFile()是一个私有函数，用来加载文件。把这段代码独立出来是因为在打开最近文件时我们还要使用它：
Spreadsheet::readFile()来读取硬盘的文件。如果读取成功，调用setCurrentFile() 更新窗口标题。否则，该函数给出一个错误的提示框。通常，在低级别的控件中给出相信的错误信息是个好的习惯，这样可以清楚知道出错的原因。
boolMainWindow::loadFile(constQString&fileName)
{
if(!spreadsheet->readFile(fileName)){
statusBar()->showMessage(tr("Loadingcanceled"),2000);
returnfalse;
}

setCurrentFile(fileName);
statusBar()->showMessage(tr("Fileloaded"),2000);
returntrue;

}
不管成功与否，程序的状态条上都显示2秒（2000毫秒）的状态信息，告诉用户程序的正在做的事情。
菜单File|Save是save()函数相应的。如果文件已经有了名字，或者是在磁盘上打开的，或者已经保存过，函数直接调用saveFile()，文件名字不变。否则调用saveAs()。

boolMainWindow::save()
{
if(curFile.isEmpty()){
returnsaveAs();
}else{
returnsaveFile(curFile);
}
}

boolMainWindow::saveFile(constQString&fileName)
{
if(!spreadsheet->writeFile(fileName)){
statusBar()->showMessage(tr("Savingcanceled"),2000);
returnfalse;
}

setCurrentFile(fileName);
statusBar()->showMessage(tr("Filesaved"),2000);
returntrue;
}

boolMainWindow::saveAs()
{
QStringfileName=QFileDialog::getSaveFileName(this,
tr("SaveSpreadsheet"),".",
tr("Spreadsheetfiles(*.sp)"));
if(fileName.isEmpty())
returnfalse;
returnsaveFile(fileName);
}
菜单File|SaveAs相应函数为saveAs()。QFileDialog::getSaveFileName()提示用户输入文件名。如果用户点击了Cancel按钮，函数返回false，并将状态传递给调用者。如果文件已经存在，getSaveFileName()询问用户是否要覆盖。在getSaveFileName()的一个默认参数就是是否要覆盖，默认参数为QFileDialog::DontConfirmOverwrite。
当用户点击了File|Close菜单或者窗口标题栏上的关闭按钮，QWidget::close()就会被调用。并发送close()信号。重新实现QWidget::closeEvent()能够拦截这个消息，以便确定是否真的要关闭窗口，防止误操作。
voidMainWindow::closeEvent(QCloseEvent*event)
{
if(okToContinue()){
writeSettings();
event->accept();
}else{
event->ignore();
}
}
如果需要存盘或者用户选择了Cancel，那么就忽视这个事件，不关闭窗口。通常如果接受了这个事件，Qt就会隐藏这个窗口。私有函数writeSettings()保存应用程序当前的设置。当最后一个窗口也关闭后，应用程序中止。如果不需要这个功能，可以设置QApplication的quitOnLastWindowClosed属性为false。这样，程序会一直运行，直到我们调用函数QApplication::quit()。
setCurrentFile()函数中，我们让curFile这个私有变量保存当前正在编辑的文件的名字。这个变量保存的是全路径名，我们用函数strippedName()删除掉文件的路径，再在窗口的标题栏显示这个文件的名字。
voidMainWindow::setCurrentFile(constQString&fileName)
{
curFile=fileName;
setWindowModified(false);
QStringshownName="Untitled";
if(!curFile.isEmpty()){
shownName=strippedName(curFile);
recentFiles.removeAll(curFile);
recentFiles.prepend(curFile);
updateRecentFileActions();
}

setWindowTitle(tr("%1[*]-%2").arg(shownName)
.arg(tr("Spreadsheet")));
}

QStringMainWindow::strippedName(constQString&fullFileName)
{
returnQFileInfo(fullFileName).fileName();
}
每一个QWidget都有一个windowModified属性，如果有文件没有保存，那么就设置为true。否则设置为false。在Mac OS X平台，如果有没有保存的文件，在窗口的标题栏的关闭按钮旁有一个小点。在其他平台，在文件名后面加一个“*”表示。只要我们保持更新windowModified属性，把“[*]”放在合适的地方，Qt就能够自动处理。
传递给setWindowTitle()的文本是：
tr("%1[*] - %2").arg(shownName).arg(tr("Spreadsheet"))
QString::arg()函数用自己的参数代替文本中的数字%n，并返回结果字符创。上面语句有两个.arg()，分别用来代替%1，%2 。如果文件名为“budget.sp”，且没有加载翻译文件，那么显示的字符串就是“budget.sp[*] - Spreadsheet”。也可以简写如下：
setWindowTitle(shownName + tr("[*] - Spreadsheet"));
但是使用arg()更加灵活且容易实现国际化。
打开文件后，我们要更新rencentFiles（最近打开文件列表）。使用removeAll()函数删除列表里的这个文件名，然后把它加在列表的前面。最后调用updateRecentFileActions()更新File菜单项。

首先我们用一个java样式的迭代器删除不存在的文件，因为有些文件可能在列表中但是已经被删除掉了。recentFiles的变量类型是QStringList。第11章详细介绍容器，迭代器及它们与c++标准模板库（STL）的关系。
voidMainWindow::updateRecentFileActions()
{
QMutableStringListIteratori(recentFiles);
while(i.hasNext()){
if(!QFile::exists(i.next()))
i.remove();
}

for(intj=0;j<MaxRecentFiles;++j){
if(j<recentFiles.count()){
QStringtext=tr("&%1%2")
.arg(j+1)
.arg(strippedName(recentFiles[j]));
recentFileActions[j]->setText(text);
recentFileActions[j]->setData(recentFiles[j]);
recentFileActions[j]->setVisible(true);
}else{
recentFileActions[j]->setVisible(false);
}
}
separatorAction->setVisible(!recentFiles.isEmpty());
}
再看文件列表，后一部分我们使用了数组索引方式。每一个文件用一个&号，数字序号，一个空格，和文件名组成，行为名字就是这个字符串。例如，如果第一个文件是C:\My Documents\tab04.sp，那么第一个行为显示的文本就是“&1 tab04.sp”。
每一个行为都有一个大data项，存储QVariant 类型的数据。QVariant能够存贮很多c++数据类型和Qt数据类型，将在第11章进行介绍。这里我们存储文件的全名，这样在将来我们打开文件时就可以很方便的找到它。
如果用户选择了一个最近打开的文件，openRecentFile()就被调用。okToContinue()用来检查是否需要存盘。这个函数特别的地方就是用QObject::sender()得到信号的发送者。
voidMainWindow::openRecentFile()
{
if(okToContinue()){
QAction*action=qobject_cast<QAction*>(sender());
if(action)
loadFile(action->data().toString());
}
}
qobject_case<T>()实现基于moc生成的元信息的动态类型转换。它返回一个QObject类的子类对象的指针，如果这个对象不能转换成类型T，返回一个空指针。和标准c++的dynamic_case<T>不同，qobject_cast<T>()只在动态库内使用。在这个例子中，我们把一个QObject指针变为一个QAction指针。如果转换成功，调用loadFile()，打开保存在QAction的data属性中保存的文件。
需要说明的是，因为我们知道发送者是一个QAction对象，如果使用static_cast<T>或者一个传统的C样式的类型转换都能正确。
```
##3.5使用对话框
```java
在这一节中，我们介绍Qt中对话框的调用：初始化对话框，显示对话框和与用户交互。我们将会使用在第二章创建的Find，Go-to-Cell对话框和Sort对话框。我们还会创建一个关于（About）对话框。
首先我们看一下Find对话框。我们希望用户能够在Find对话框和Spreadsheet应用程序的主窗口之间自由切换，所以Find对话框应该是无模式的。一个无模式的对话框就是在程序运行过程中不依赖其他窗口是否显示的对话框。
创建无模式对话框后，一般要连接信号和槽函数用来响应用户输入。 
当用户想在表格中查找文本时，Find对话框就会显示。用户点击了Edit|Find菜单，find槽函数就会调用，弹出Find对话框。这时对话框的有以下三种可能： 

voidMainWindow::find()
{
if(!findDialog){
findDialog=newFindDialog(this);
connect(findDialog,SIGNAL(findNext(constQString&,
Qt::CaseSensitivity)),
spreadsheet,SLOT(findNext(constQString&,
Qt::CaseSensitivity)));
connect(findDialog,SIGNAL(findPrevious(constQString&,
Qt::CaseSensitivity)),
spreadsheet,SLOT(findPrevious(constQString&,
Qt::CaseSensitivity)));
}
findDialog->show();
findDialog->activateWindow();
}

1、 第一次调用Find对话框
2、 用户已经调用过，但是给关闭了
3、 用户已经调用过，且仍然显示
如果Find对话框还不存在，那么创建对话框，连接findNext()和findPrevious()两个信号到相应的Spreadsheet槽函数。当然我们也可以在MainWindow的构造函数中创建，但是在需要的时候再创建可以加快程序的启动时间，而且，如果在程序运行期间没有调用这个对话框，还可以节约内存。
接着我们调用show()和activateWindow()确保窗口是可见的，激活的。单独调用show()是能够显示并激活窗口的。但是如果调用时，Find对话框是可见的，show()就不做任何事情，调用activateWindow()就有必要了。所以后面几行还可以这样写：
if (findDialog->isHidden()) {
 findDialog->show();
} else {
 findDialog->activateWindow();
}

接着我们来看Go-to-Cell对话框是一个模式对话框。我们需要用户弹出对话框，在切换到程序的其他窗口前关闭它。模式对话框就是弹出后，在关闭之前，它阻止程序的其他消息和其他进程的干扰，也不能切换到其他窗口。我们以前使用过的文件对话框和消息提示对话框都是模式对话框。
使用show()显示的对话框是无模式对话框。用exec()显示的对话框是模式对话框。如果对话框被接受，QDialog::exec()函数返回true（QDialog::Accepted），否则返回false（QDialog::Rejected）。在第二章创建Go-to-Cell对话框时，我们连接了ok按钮到accept()，cancel按钮连接到了reject()。如果用户点击了Ok按钮，我们就把当前的网格设为编辑框中的值。
voidMainWindow::goToCell()
{
GoToCellDialogdialog(this);
if(dialog.exec()){
QStringstr=dialog.lineEdit->text().toUpper();
spreadsheet->setCurrentCell(str.mid(1).toInt()-1,
str[0].unicode()-'A');
}
}


 函数QTableWidget::setCurrentCell()需要两个参数：一个行序号和一个列序号。在Spreadsheet程序中，网格A1对应(0,0)，B27对应(26,1)。为了从QLineEdit::text()中返回的QString得到行序号，使用QString::mid()函数（得到从mid()中指定的位置到字符串的最后）然后用QString::toInt()得到整数值后减1。至于列序号，我们得到字符串的第一个字符减去字母"A"的unicode的数字值。在创建这个对话框的时候，我们使用了QRegExpValidator确保能够得到正确的格式。
goToCell()和以前创建控件的代码不同，这一次是在栈上创建GoToCellDialog。如果多写一行代码，可以用new和delete实现：
void MainWindow::goToCell()
{
 GoToCellDialog *dialog = new GoToCellDialog(this);
 if (dialog->exec()) {
 QString str = dialog->lineEdit->text().toUpper();
 spreadsheet->setCurrentCell(str.mid(1).toInt() - 1,
 str[0].unicode() - 'A');
 }
 delete dialog;
}
在栈上创建对话框是一个常用的编程模式，因为我们使用完这个控件以后就不再需要了，在调用完函数后能够自动析构它。
现在我们看sort对话框。Sort对话框是一个模式对话框，使用户能够按列排序选中的区域。
void MainWindow::sort()
{
 SortDialog dialog(this);
 QTableWidgetSelectionRange range = spreadsheet->selectedRange();
 dialog.setColumnRange('A' + range.leftColumn(),
 'A' + range.rightColumn());
 if (dialog.exec()) {
 SpreadsheetCompare compare;
 compare.keys[0] =
 dialog.primaryColumnCombo->currentIndex();
 compare.keys[1] =
 dialog.secondaryColumnCombo->currentIndex() - 1;
 compare.keys[2] =
 dialog.tertiaryColumnCombo->currentIndex() - 1;
 compare.ascending[0] =
 (dialog.primaryOrderCombo->currentIndex() == 0);
 compare.ascending[1] =
 (dialog.secondaryOrderCombo->currentIndex() == 0);
 compare.ascending[2] =
 (dialog.tertiaryOrderCombo->currentIndex() == 0);
 spreadsheet->sort(compare);
 }
}
在sort()函数中，我们使用了同goToCell()同样的模式：
1、在栈上创建对话框并初始化。
2、用exec()显示对话框。
3、如果用户点击了ok，得到用户在对话框控件中的输入并使用这个字符串。
函数setColumnRange()得到选定的列，下图是一个排序的例子，B列为主排序列，A列为第二排序列，按降序排列。例如使用途中的选定区域，range.leftColumn()得到0，'A'+0='A'，range.rightColumn()得到2，'A'+2='C'。

compare对象存储第一，第二，第三排序列和它们排序顺序（在下一章我们将会对SpreadsheetCompare进行定义）。在Spreadsheet::sort()中会使用到这个对象。keys数组存储的是要排列的列序号。例如，如果选定的区域是从C2到E5，列C的位置就是0，ascending数组是每一列排序的顺序。QComboBox::currentIndex()得到当前选定项目的序号，顺序是从0开始。对于第一，第二排序列。还需要用当前值减去"None"项目的值。
sort()函数已经可以工作了，但是有点脆弱。它假定了Sort对话框只能用这种固定的方式实现，有下拉框，需要None项目。如果我们重新设计Sort对话框，我们还要重写这段代码。如果只在一个地方这样调用了，维护一次也就够了。但是如果在多个地方都使用了这个对话框，那么维护这些代码就成了程序员的恶梦。
一个更加强壮的方法是让SortDialog自己创建Spreadsheetcompare对象，这样可以大大减少了MainWindow::sort()的代码。
void MainWindow::sort()
{
 SortDialog dialog(this);
 QTableWidgetSelectionRange range = spreadsheet->selectedRange();
 dialog.setColumnRange('A' + range.leftColumn(),
 'A' + range.rightColumn());
 if (dialog.exec())
 spreadsheet->performSort(dialog.comparisonObject());
}
这样控件之间的耦合度就小多了，如果多次使用了这个对话框，这是一个非常正确的选择。

一个让程序更加强壮的方法是在初始化SortDialog对话框的时候传递Spreadsheet对象的指针，是对话框能够直接操作Spreadsheet。这样SortDialog只是作为一个控件，使SortDialog更加通用，MainWindow::sort()函数也更加简单：
void MainWindow::sort()
{
 SortDialog dialog(this);
 dialog.setSpreadsheet(spreadsheet);
 dialog.exec();
}

这个sort()函数和第一个sort()函数相比：这里调用函数不需要知道对话框的实现细节，也不需给对话框提供任何数据结构。当对话框需要适应数据的实时改变时这样实现很必要。第一种方法调用函数很脆弱，同样如果数据结构改变了，最后一种方法也会失败。
有些程序员坚持用一种方式使用对话框。这样的好处是简单，易于实现，但是同时就失去了其他实现模式的优点。至于到底用那种模式则需要根据实际情况而定。
最后我们实现About对话框。我们也可以象创建Find，Go-to-Cell对话框一样实现一个用户子定义的对话框来显示程序的有关信息，但是由于大多About对话框的样式都是一样的，所以Qt给出了一个简单的解决方案。
void MainWindow::about()
{
 QMessageBox::about(this, tr("About Spreadsheet"),
 tr("<h2>Spreadsheet 1.1</h2>"
 "<p>Copyright &copy; 2006 Software Inc."
 "<p>Spreadsheet is a small application that "
 "demonstrates QAction, QMainWindow, QMenuBar, "
 "QStatusBar, QTableWidget, QToolBar, and many other "
 "Qt classes."));
}
调用QMessageBox::about()静态函数可以得到下图这样的About对话框。除了对话框的图标外，这和QMessageBox::warning()显示的对话框很相似。


到目前为止我们已经使用了几个QMessageBox和QFileDialog的静态函数。这些函数创建一个对话框，进行初始化然后调用exec()显示出来。当然，首先创建QMessageBox或者QFileDialog，然后显式调用exec()或者show()也是可以的，并且一样方便。
```
##3.6存储设置
```java
在MainWindow构造函数中，我们调用readSettings()得到应用程序保存的设置选项。同样在closeEvent()中我们调用writeSettings()保存当前应用程序的设置。这是MainWindow需要实现的最后两个成员函数。
void MainWindow::writeSettings()
{
 QSettings settings("Software Inc.", "Spreadsheet");
 settings.setValue("geometry", geometry());
 settings.setValue("recentFiles", recentFiles);
 settings.setValue("showGrid", showGridAction->isChecked());
 settings.setValue("autoRecalc", autoRecalcAction->isChecked());
}
在writeSettring()中保存程序主窗口的几何信息（位置和大小），最近打开的文件列表，是否显示网格和是否自动计算属性。
在缺省情况下，QSettings根据平台特性存储应用程序的设置。在Windows中使用注册表；在Unix中把数据存贮在文本文件中；在Mac OS X平台上使用Core Foundation Preference API。
在构造函数中传递软件厂商和应用程序的名字，这些信息用来确定特定平台下应用程序设置文件的位置。
QSettings使用键值对存贮设置。键相当于一个文件系统目录，子键通过路径样式的语法确定（例如findDialog/matchCase），或者使用beginGroup()和endGroup()对。
settings.beginGroup("findDialog");
settings.setValue("matchCase", caseCheckBox->isChecked());
settings.setValue("searchBackward", backwardCheckBox->isChecked());
settings.endGroup();
对应的值可是bool，double，QString，QStringList，或者是其他QVariant支持的数据类型，也包括注册过的用户自定义类型。
void MainWindow::readSettings()
{
 QSettings settings("Software Inc.", "Spreadsheet");
 QRect rect = settings.value("geometry",
 QRect(200, 200, 400, 400)).toRect();
 move(rect.topLeft());
 resize(rect.size());
 recentFiles = settings.value("recentFiles").toStringList();
 updateRecentFileActions();
 bool showGrid = settings.value("showGrid", true).toBool();
 showGridAction->setChecked(showGrid);

 bool autoRecalc = settings.value("autoRecalc", true).toBool();
 autoRecalcAction->setChecked(autoRecalc);
}

readSettings()函数读取writeSettings()保存的程序设置。函数value()中的第二个参数是在没有这项设置时取的默认值。一般默认值在第一次运行程序时使用。在读取最近程序列表时，没有第二个参数，则程序第一次运行时为空。
Qt 提供了QWidget::setGeometry()函数做为QWidget::geometry()的补充。但是在X11上由于窗口管理器多样的原因不能准确实现。所以我们使用move()和resize()。在http://doc.trolltech.com/4.1/geometry.html中有详细解释。
MainWindow中要保存的设置，在readSettings()和writeSettings()只是一种可行方法之一。QSettings对象可以在程序运行过程中的任何时间任何位置读取和修改这些设置。

到现在为止，我们已经完成了MainWindow的实现。在一下的几个小节中，我们将要讨论让Spreadsheet程序支持多文档，怎样显示启动画面。在下一章中，我们将会实现程序功能，如处理公式，排序等。
```
##3.7多文档
```java
现在我们开始实现Spreadsheet程序的main()函数：
include <QApplication>
include "mainwindow.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow mainWin;
    mainWin.show();
    return app.exec();
}
这个main()函数和以前实现的稍有不同：我们在堆栈上创建了MainWindow实例。在程序中止的时候，MainWindow自动销毁。
使用以上的main()函数，Spreadsheet程序提供一个主窗口，一次只能处理一个文档。如果我们希望在同时处理多个文档，我们就要同时启动多个Spreadsheet程序。这对用户来说很不方便，他们更喜欢在一个应用程序实例中打开多个窗口，就如同一个web浏览器可以同时打开多个窗口一样。
为了处理多文档，我们需要对Spreadsheet进行一点修改。首先File菜单要进行修改：
?File|New 创建一个带有空文档的新的主窗口，而不是重新使用已经存在的主窗口。 
?File|Close 关闭当前主窗口。 
?File|Exit 关闭所有窗口。 
在原来的程序版本中没有Close菜单项，因为这个菜单项和Exit时一样。
新的main()函数变为这样：
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow *mainWin = new MainWindow;
    mainWin->show();
    return app.exec();
}
由于有了多个主窗口，我们需要用new创建MainWindow实例，这样当保存后就可以使用delete删除MainWindow实例。
槽函数MainWindow::newFile()要改成这样：
void MainWindow::newFile()
{
    MainWindow *mainWin = new MainWindow;
    mainWin->show();
}
我们只是简单的创建一个新的MainWindow实例。奇怪的是我们没有保存新窗口的指针，这是因为Qt会为我们记录所有窗口的地址。
在MainWindow::createActions()中，我们需要Close和Exit行为：
void MainWindow::createActions()
{
    ...
    closeAction = new QAction(tr("&Close"), this);
    closeAction->setShortcut(tr("Ctrl+W"));
    closeAction->setStatusTip(tr("Close this window"));
    connect(closeAction, SIGNAL(triggered()), this, SLOT(close()));
    exitAction = new QAction(tr("E&xit"), this);
    exitAction->setShortcut(tr("Ctrl+Q"));
    exitAction->setStatusTip(tr("Exit the application"));
    connect(exitAction, SIGNAL(triggered()),
            qApp, SLOT(closeAllWindows()));
    ...
}
函数QApplication::closeAllWindows()关闭所有应用程序的窗口，除非有些窗口拒绝了这个关闭事件。这个功能是很需要的。因为只要关闭一个窗口，MainWindow::closeEvent()就会调用，这样我们就不用担心有些文档没有存盘。
到现在，看起来我们的程序已经能够处理多文档窗口了。但是还有一个隐藏的问题：如果用户不停的创建关闭主窗口，那么机器最终会耗尽所有内存。因为我们在newFile()中不停的创建主窗口 但是却没有删除它。用户关闭一个窗口只是把它隐藏，窗口实例一致在内存中。在内存中不用的主窗口越来越多，这个问题就很严重了。
解决这个问题很简单，在构造函数中我们把窗口属性设置为Qt::WA_DeleteOnClose就可以了：
MainWindow::MainWindow()
{
    ...
    setAttribute(Qt::WA_DeleteOnClose);
    ...
}
这样Qt就在窗口关闭的同时销毁它。QWidgets有许多可以影响行为的属性，Qt::WA_DeleteOnClose只是其中的一个。
内存泄漏只是我们需要处理的问题之一。在我们的原来程序设计中，我们假定只有一个主窗口。如果创建了多个窗口，那么每一个窗口都已个最近打开的文档和自己的设置。很明显，最近打开的文档应该是对程序全局有效的。我们可以声明recentFiles为静态变量，这样在整个程序运行期间就只有一份拷贝。这样我们就需要在调用updateRecentFilesActions()函数时，所有的主窗口都要调用，代码实现如下：
foreach (QWidget *win, QApplication::topLevelWidgets()) {
    if (MainWindow *mainWin = qobject_cast<MainWindow *>(win))
        mainWin->updateRecentFileActions();
}
上面的代码用到了Qt的foreach（这将在第11章介绍）遍历所有程序窗口，类型为MainWindow的窗口全部调用updateRecentFilesActions()。选项ShowGrid和AutoRecalculate也要这样处理进行同步，确保同一个文件不会调用两次。
一个主窗口只能处理一个文档的程序称为SDI（single document interface）程序。能处理多个文档的程序称之为MDI（Multiple document interface）程序。Qt能够在所有操作系统平台上支持SDI和MDI程序
```
##3.8启动画面
```java
许多应用程序在启动时显示一个画面。在程序启动很慢时，程序员用这种方法可以让启动时间感觉不那么长，还有用这个画面满足市场的一些要求。给Qt应用程序加一个启动画面很简单，需要使用的类是QSplashScreen。
在窗口没有显示之前，QSplashScreen显示一个图片，他还可以在图片上显示文字信息提示用户当前程序初始化的进度。一般情况下，启动画面代码在main()函数中，加在调用QApplication::exec()之前。
下面的一个程序的main()函数使用QSplashScreen显示一个启动画面，同时显示加载的模块信息和网络连接情况。
int main(int argc, char *argv[])
{
 QApplication app(argc, argv);
 QSplashScreen *splash = new QSplashScreen;
 splash->setPixmap(QPixmap(":/images/splash.png"));
 splash->show();
 Qt::Alignment topRight = Qt::AlignRight | Qt::AlignTop;
 splash->showMessage(QObject::tr("Setting up the main window..."),
 topRight, Qt::white);
 MainWindow mainWin;
 splash->showMessage(QObject::tr("Loading modules..."),
 topRight, Qt::white);
 loadModules();
 splash->showMessage(QObject::tr("Establishing connections..."),
 topRight, Qt::white);
 establishConnections();
 mainWin.show();
 splash->finish(&mainWin);
 delete splash;
 return app.exec();
}
Spreadsheet程序的用户界面部分我们已经完成了。在下一章中我们将会实现表格的核心功能。
```