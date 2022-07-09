##2.1派生对话框类
```java
第一个例子是一个用C++实现的查找对话框。我们把这个对话框实现为一个类，这样它就是一个独立的控件，并有自己的信号（signal）和slot函数
类的源代码分别放在finddialog.h和finddialog.cpp中。首先看finddialog.h的代码
1 #ifndef FINDDIALOG_H
2 #define FINDDIALOG_H
3 #include <QDialog>
4 class QCheckBox;
5 class QLabel;
6 class QLineEdit;
7 class QPushButton;
8 class FindDialog : public QDialog
9 {
10 Q_OBJECT
11 public:
12 FindDialog(QWidget *parent = 0);
13 signals:
14 void findNext(const QString &str, Qt::CaseSensitivity cs);
15 void findPrevious(const QString &str, Qt::CaseSensitivity cs);
16 private slots:
17 void findClicked();
18 void enableFindButton(const QString &text);
19 private:
20 QLabel *label;
21 QLineEdit *lineEdit;
22 QCheckBox *caseCheckBox;
23 QCheckBox *backwardCheckBox;
24 QPushButton *findButton;
25 QPushButton *closeButton;
26 };
27 #endif
一共27行，第1，2，27行是为了避免头文件被多次包含。
第3行包含QDialog头文件，这个类从QDialog继承，QDialog从QWidget继承。
第4至7行是用到的Qt中类的前向声明。通过前向声明，编译器就知道这个类已经存在，而不用写出包含的头文件。这个问题稍后还要讲。
第8至26行是类FindDialog的定义。
第10行，Q_OBJECT是一个宏定义，如果类里面用到了signal或者slots，就要声明这个宏。
第12行， FindDialog(QWidget *parent = 0);构造函数是Qt控件类的标准格式，默认的父参数为NULL，说明没有父控件。
第13行，signal声明了这个对话框发出的两个信号，如果选择向前查找，那么对话框就发出findPrevious()信号，否则，发出findNext()信号。signal也是一个宏，在编译之前，C++预处理把它变成标准的c++代码。Qt::CaseSensitivity是一个枚举类型，有Qt::CaseSensitive和Qt::CaseInsensitive两个值。
在类的私有部分，声明有两个slot函数。为了实现这两个函数，需要用到对话框的其他控件的信息，所以保存了一些控件的指针。slot关键字和signal一样，也是一个宏。
对于私有成员变量，我们只是使用了它们的指针，没有对它们进行存取操作，编译器不需要知道它们的详细定义，所以只使用了这些类的前向声明。当然，也可以使用<QCheckBox>，<QLabel>等，但是，使用前向声明会让编译速度更快一些。
下面看一下finddialog.cpp源文件代码：
文件头和构造函数部分
1 #include <QtGui>
2 #include "finddialog.h"
3 FindDialog::FindDialog(QWidget *parent)
4 : QDialog(parent)
5 {
6 label = new QLabel(tr("Find &what:"));
7 lineEdit = new QLineEdit;
8 label->setBuddy(lineEdit);
9 caseCheckBox = new QCheckBox(tr("Match &case"));
10 backwardCheckBox = new QCheckBox(tr("Search &backward"));
11 findButton = new QPushButton(tr("&Find"));
12 findButton->setDefault(true);
13 findButton->setEnabled(false);
14 closeButton = new QPushButton(tr("Close"));
15 connect(lineEdit, SIGNAL(textChanged(const QString &)),
16 this, SLOT(enableFindButton(const QString &)));
17 connect(findButton, SIGNAL(clicked()),
18 this, SLOT(findClicked()));
19 connect(closeButton, SIGNAL(clicked()),
20 this, SLOT(close()));
21 QHBoxLayout *topLeftLayout = new QHBoxLayout;
22 topLeftLayout->addWidget(label);
23 topLeftLayout->addWidget(lineEdit);
24 QVBoxLayout *leftLayout = new QVBoxLayout;
25 leftLayout->addLayout(topLeftLayout);
26 leftLayout->addWidget(caseCheckBox);
27 leftLayout->addWidget(backwardCheckBox);
28 QVBoxLayout *rightLayout = new QVBoxLayout;
29 rightLayout->addWidget(findButton);
30 rightLayout->addWidget(closeButton);
31 rightLayout->addStretch();
32 QHBoxLayout *mainLayout = new QHBoxLayout;
33 mainLayout->addLayout(leftLayout);
34 mainLayout->addLayout(rightLayout);
35 setLayout(mainLayout);
36 setWindowTitle(tr("Find"));
37 setFixedHeight(sizeHint().height());
38 }
到这里FindDialog的构造函数就完成了。在传见控件和布局时我们使用了new，一般情况下，我们还需要写析构函数delete这些控件。
但是在Qt中这是不需要的，当父控件销毁时，Qt自动删除它所有的子控件和布局。 
下面是FindDialog类的两个slot函数：
39 void FindDialog::findClicked()
40 {
41 QString text = lineEdit->text();
42 Qt::CaseSensitivity cs =
43 caseCheckBox->isChecked() ? Qt::CaseSensitive
44 : Qt::CaseInsensitive;
45 if (backwardCheckBox->isChecked()) {
46 emit findPrevious(text, cs);
47 } else {
48 emit findNext(text, cs);
49 }
50 }
51 void FindDialog::enableFindButton(const QString &text)
52 {
53 findButton->setEnabled(!text.isEmpty());
54 }
当用户点击findButton按钮，findClicked()就会调用，根据backwardCheckBox状态，他发出findPrevious()或者findNext()信号。emit也是一个Qt的宏。
当用户改变lineEdit中的文本，enableFindButton()slot函数就会调用。如果输入了文本，那么让findButton有效，否则就无效。
最后，创建main.cpp测试FindDialog对话框。
1 #include <QApplication>
2 #include "finddialog.h"
3 int main(int argc, char *argv[])
4 {
5 QApplication app(argc, argv);
6 FindDialog *dialog = new FindDialog;
7 dialog->show();
8 return app.exec();
9 }
运行qmake编译程序。由于在FindDialog中包含了Q_OBJECT宏，由qmake生成的makefile会保换特殊的规则运行moc（Qt的原对象编译器）。
为了确保moc正确工作，类定义必须放在头文件而不能放在实现文件中。由moc生成的代码中包含这个头文件，并加入它自己实现的C++代码。
使用了Q_OBJECT宏的类必须运行moc。如果使用qmake，那么makefile里自动包含相关的规则。如果忘记了运行moc，就会发生连接错误。不同的编译器给出的提示信息不同，有的会非常晦涩。GCC给出的错误信息如下：
 finddialog.o: In function 'FindDialog::tr(char const*, char const*)':
 /usr/lib/qt/src/corelib/global/qglobal.h:1430: undefined reference to
 'FindDialog::staticMetaObject'
 
Visual C++中的输出是这样:
 finddialog.obj : error LNK2001: unresolved external symbol
 "public:~virtual int __thiscall MyClass::qt_metacall(enum QMetaObject
 ::Call,int,void * *)"
这时需要重新运行qmake，更新makefile，然后编译程序。
运行程序，如果看到了快键，测试ALT+W,ALT+C,ALT+B,ALT+F引发相应的处理程序。使用TAB键在将焦点改变到不同的控件上。默认的TAB键是控件创建的顺序。QWidget::setTabOrder()可以改变这个顺序。
提供合适的tab顺序和快键可以让用户不用鼠标也可以运行程序，通过键盘可以快速控制程序。
```
##2.2深入信号和槽
```java
信号和槽是Qt编程的一个重要部分。这个机制可以在对象之间彼此并不了解的情况下将它们的行为联系起来。在前几个例程中，我们已经连接了信号和槽，声明了控件自己的信号和槽，并实现了槽函数，发送了信号。现在来更深入了解这个机制。
槽和普通的c++成员函数很像。它们可以是虚函数（virtual），也可被重载（overload），可以是公有的（public），保护的（protective），也可是私有的（private），它们可以象任何c++成员函数一样被调用，可以传递任何类型的参数。不同在于一个槽函数能和一个信号相连接，只要信号发出了，这个槽函数就会自动被调用。
connect函数语法如下：
connect(sender, SIGNAL(signal), receiver, SLOT(slot));
sender和receiver是QObject对象指针，signal和slot是不带参数的函数原型。SIGNALE()和SLOT()宏的作用是把他们转换成字符串。
在目前有的例子中，我们已经连接了不同的信号和槽。实际使用中还要考虑如下一些规则：
1、一个信号可以连接到多个槽：
connect(slider, SIGNAL(valueChanged(int)),spinBox, SLOT(setValue(int)));
connect(slider, SIGNAL(valueChanged(int)),this, SLOT(updateStatusBarIndicator(int)));
当信号发出后，槽函数都会被调用，但是调用的顺序是随机的，不确定的。
2、多个信号可以连接到一个槽
connect(lcd, SIGNAL(overflow()), this, SLOT(handleMathError()));
connect(calculator, SIGNAL(divisionByZero()),this, SLOT(handleMathError()));
任何一个信号发出，槽函数都会执行。
3、一个信号可以和另一个信号相连
connect(lineEdit, SIGNAL(textChanged(const QString &)),
 this, SIGNAL(updateRecord(const QString &)))；
第一个信号发出后，第二个信号也同时发送。除此之外，信号与信号连接上和信号和槽连接相同。

4、连接可以被删除
disconnect(lcd, SIGNAL(overflow()),this, SLOT(handleMathError()));
这个函数很少使用，一个对象删除后，Qt自动删除这个对象的所有连接。
信号和槽函数必须有着相同的参数类型，这样信号和槽函数才能成功连接：
connect(ftp, SIGNAL(rawCommandReply(int, const QString &)),this, SLOT(processReply(int, const QString &)));
如果信号里的参数个数多于槽函数的参数，多余的参数被忽略：
connect(ftp, SIGNAL(rawCommandReply(int, const QString &)),this, SLOT(checkErrorCode(int)));
如果参速类型不匹配，或者信号和槽不存在，在debug状态时，Qt会在运行期间给出警告。如果信号和槽连接时包含了参数的名字，Qt将会给出警告。
以前我们列举的例子中都是控件的信号和槽。但是信号和槽机制在QObject中就实现了，可以实现在任何从QObject继承的子类中。
class Employee : public QObject
{
 Q_OBJECT
public:
 Employee() { mySalary = 0; }
 int salary() const { return mySalary; }
public slots:
 void setSalary(int newSalary);
signals:
 void salaryChanged(int newSalary);
private:
 int mySalary;
};
void Employee::setSalary(int newSalary)
{
 if (newSalary != mySalary) {
 mySalary = newSalary;
 emit salaryChanged(mySalary);
 }
}
注意，只有newSalary != mySalary时才发出salary-Changed()信号，这样避免了死循环的出现。
×××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××
Qt的Meta-Object系统
Qt的一个最主要的成功是对C++扩展，即把彼此独立的软件模块连接起来，而不需要模块间的任何细节。
这个机制就是Meta-Object系统，它提供了两个关键的用途：信号和槽和introspection（内省）。introspection功能允许应用程序在运行时得到QObjec它子类的“meta-information”，这对实现信号和槽是很必要的，包括全部信号和槽的列表，和类的名字。这个机制还提供了属性（在Qt Designer中使用）和文本翻译（国际化）支持。它们构成了QSA（Qt Script for Application）的基础。
标准C++不提供Qt meta-object系统需要的动态meta-information。Qt提供了一个独立的工具moc，通过定义Q_OBJECT宏实现到C++函数的转变。moc是用纯c++实现的，因此可以使用在任何C++编译器中。
这个机制工作过程如下：
Q_OBJECT声明了一些QObject子类必须实现的内省函数：metaObject()，TR()，qt_metacall()等。
Qt的moc工具实现Q_OBJECT宏声明的函数和所有的信号。
QObject成员函数connect()和disconnect()使用这些内省函数实现信号和槽的连接。
以上这些是通过qmake，moc和QObject自动处理的，程序员通常不用考虑它们。如果你感到对此好奇，可以查看QMetaObject类文档和moc实现的c++代码。
```
##2.3快速设计对话框
```java
通常程序员们都是用c++源代码编写Qt应用程序，Qt也是很容易用来编写的。然而，许多程序员更喜欢用可视化的方法设计对话框，这样能更快速更容易对对话框进行修改。
Qt Designer满足了程序员的这一要求，提供了可视化设计对话框的方法。它可以给一个应用程序提供全部或者部分对话框。用Qt Designer设计的对话框和用c++代码写成的对话框是一样的，可以用做一个常用的工具，并不对编辑器产生影响。
在这一节中，我们使用Qt Designer创建Go-to-Cell对话框，无论用编写代码的方式还是用Qt Designer，创建对话框都有如下基本的步骤：
1、创建和初始化子控件。
2、把子控件放到布局管理器中。
3、设置tab顺序。
4、创建信号和槽。
5、实现对话框的自己的槽函数。
在windows平台Qt的安装目录的bin目录下，点击desinger.exe，或者在unix平台，在命令行上输入designer。当Qt Designer启动后，它会列出一个控件模板的列表，选择一个模板，进入设计。
**************************
原文中对Qt Designer的介绍略去不想翻译了，只要稍有点界面编程基础的都可以轻松使用。如果确实需要，以后再补上。
我个人不喜欢使用这个东东，因为要多一个文件要维护，当然如果要频繁修改所设计的对话框，那这种方法还是很方便的。但不管怎么样，最终都要修改源代码。所以我还是比较喜欢用源代码的方式把控件手工写出来。
我想主要介绍把对话框设计好以后，保存为.ui文件后的处理。
**************************
假如设计好的文件保存在gotocell目录中，命名为gotocelldialog.ui中，然后在同一个目录下创建一个main.cpp文件，编码如下：
#include <QApplication>
#include <QDialog>
#include "ui_gotocelldialog.h"
int main(int argc, char *argv[])
{
 QApplication app(argc, argv);
 Ui::GoToCellDialog ui;
 QDialog *dialog = new QDialog;
 ui.setupUi(dialog);
 dialog->show();
 return app.exec();
}
保存后，在该目录下运行qmake，创建.pro文件，然后运行qmake -project生成makefile文件。qmake可以发现gotocelldialog.ui文件，然后就会调用uic（Qt的用户界面编译器），uic工具把gotocelldialog.ui转换成c++代码，保存在ui_gotocelldialog.h中。
在ui_gotocelldialog.h中，包含了Ui::GoToCellDialog类的定义，这个类和gotocelldialog.ui等价。这个类声明成员变量存储对话框的子控件和布局管理器，setupUi()函数初始化对话框。
这个类的定义看起来有点象下面这个样子：
class Ui::GoToCellDialog
{
public:
 QLabel *label;
 QLineEdit *lineEdit;
 QSpacerItem *spacerItem;
 QPushButton *okButton;
 QPushButton *cancelButton;
 ...
 void setupUi(QWidget *widget) {
 ...
 }
};
这个类没有父类。使用时创建一个QDialog，把它传递给setupUi()函数。
运行这个程序，对话框将会显示出来，但是有些功能它还不能实现：
1、Ok按钮是不可用状态的
2、Cancel按钮不作任何事情
3、编辑框除可以输入许可的字符或者数字外，还可以输入任何文本
我们可以编写代码，让这个对话框变得有用起来。最直接的方法是创建一个新类，继承QDialog和Ui::GoToCell-Dialog，补上缺少的功能。（这说明任何软件问题可以通过添加一层间接包装来简单解决）。通常命名新类规则是把去掉uic生成的类名去掉Ui::前缀。
创建gotocelldialog.h头文件，写下如下代码：
#ifndef GOTOCELLDIALOG_H
#define GOTOCELLDIALOG_H
#include <QDialog>
#include "ui_gotocelldialog.h"
class GoToCellDialog : public QDialog, public Ui::GoToCellDialog
{
 Q_OBJECT
public:
 GoToCellDialog(QWidget *parent = 0);
private slots:
 void on_lineEdit_textChanged();
};
#endif
新建gotocelldialog.cpp源文件，实现这个类：
#include <QtGui>
#include "gotocelldialog.h"
GoToCellDialog::GoToCellDialog(QWidget *parent)
 : QDialog(parent)
{
 setupUi(this);
 QRegExp regExp("[A-Za-z][1-9][0-9]{0,2}");
 lineEdit->setValidator(new QRegExpValidator(regExp, this));
 connect(okButton, SIGNAL(clicked()), this, SLOT(accept()));
 connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
}
void GoToCellDialog::on_lineEdit_textChanged()
{
 okButton->setEnabled(lineEdit->hasAcceptableInput());
}
在构造函数中，我们调用setupUi()初始化这个对话框。由于多继承，我们可以直接使Ui::GoToCellDialog的成员。创建了用户界面以后，我们可以把子控件的信号和槽函数连接起来。
在构造函数中，我们还创建一个许可器（validator）限制编辑框输入的范围。Qt提供了三个许可器类：QIntValidator，QDoubleValidator和QRegExpValidator。这里我们使用了QRegExpValidator，使用的表达式为“[A-Za-z][1-9][0-9]{0,2}”这个表达式的意思是第一个字符输入为大写或者小写字母，第二个字符为一个数字范围是1到9，第三个字符是一个数字范围为0到9。在QRegExpValidator的构造函数中，第二个参数为this，把当前类作为它的父控件，这样就可以不用删除它，父控件析构时可以被自动删除。
Qt的父子机制在QObject中实现的。当我们创建一个带有父的对象（如一个子控件，一个许可器，布局管理器等）时，父对象把子对象放到自己的子对象列表中。父对象被删除时，它查找自己的子对象并把每一个删除掉。这些子对象再把自己的子对象删除掉，如此递归，知道删除所有对象。
这种父子对象的机制简化了内存管理，减少了内存泄漏的危险。需要程序员删除的对象就是我们使用new创建的没有父对象的对象。如果我们在父对象存在时删除了它的一个子对象，Qt将会在父列表中自动删除。（需要记住的是Qt只是删除有父的对象，父对象还是需要手动删除的，还有就是那些用new申请的没有指定父的内存，一般情况下，在对话框里的子控件，许可器和布局管理器由Qt自己管理，其他还要程序员小心删除）
对于控件来讲，父对象还有一个意义：子控件在父对象的显示区域内显示。当父控件删除后，子控件不但在内存中被删除，它也同时在屏幕上消失。
在构造函数的最后两行，把QDialog的accept()函数连接到OK按钮的点击信号，把Cancel按钮的点击信号连接到reject()函数。这两个槽函数都关闭这个对话框，但是accept()返回 QDialog::Accepted（值为1），reject()返回值为QDialog::Rejected（值为0）。不同的返回值可以判断用户点击了那个按钮。
on_lineEdit_textChanged()槽函数控制Ok按钮的可用状态，通过编辑框中的输入字符，如果字符有效Ok按钮则有效，否则为不可用状态。QLineEdit::hasAcceptableInput()根据我们在构造函数中设置的许可器返回bool值。
这就完成了这个对话框，现在重写这个main.cpp文件：
#include <QApplication>
#include "gotocelldialog.h"
int main(int argc, char *argv[])
{
 QApplication app(argc, argv);
 GoToCellDialog *dialog = new GoToCellDialog;
 dialog->show();
 return app.exec();
}
编译这个程序（qmake -project； qmake gotocell.pro）然后运行。输入“A12”，Ok按钮变为可用。试着输入一行随意字符，观察许可器的反映。点击Cancel按钮关闭这个对话框。
使用qt Designer可以不改变源程序的情况下改变对话框的设计。如果对话框用C++代码编写，改变它将会很费力的。使用Qt Designer，uic自动重新生成源文件。不会浪费任何时间。
```
##2.4能够改变的对话框
```java
前面几章我们设计的对话框都是不能改变它的样子的。但是有时需要对话框根据要求进行适当的改变。两个最常用的需要改变的对话框是可扩展对话框和多页对话框。这两种类型的可以通过代码编写，也可以用Qt Designer设计。
可扩展对话框通常外观简单，带有一个可扩展按钮来切换对话框的简单外观和可扩展外观。这种对话框通常为了迎合普通用户和高端用户而设计的，如果没有特别请求隐藏高级应用部分。在这一节，我们使用Qt Designer设计一个可扩展对话框。
对话框是一个表格程序的排序对话框，对用户选择的一些列按要求排列。对话框的简单外观允许用户输入一个简单排序关键词，扩展部分允许输入两个额外的排序关键词。一个More按钮使用户在简单外观和扩展外观进行切换。
我们使用Qt Designer创建这个可扩展的对话框，在运行时刻隐藏高级功能，这个看起来很复杂的对话框用Qt Designer可以很容易实现。首先设计好第一个关键词，第二个和第三个关键词通过复制就可以得到：
1、启动File|New菜单，选择“Dialog with Buttons Right”模板。
2、创建More按钮，并将它托到右边的垂直布局管理器中，放到垂直空白的下面。设置按钮的文本属为“&More”，它的checkable属性为“true”，设置Ok按钮的default属性为true。
3、创建一个组合框，两个标签，两个下拉组合框和一个水平空白，先把它们放在对话框的任何地方。
4、把组合框拖动大些，把3中其他控件拖动到其中，按比例调整位置。
5、第二个下拉框宽度调整为第一个下拉框的二倍。
6、设置组合框的title属性为“&Primary Key”，第一个标签的text属性为“Column:”，第二个标签的text属性为“Order:”。
7、设置第一个下拉框的第一个项目文本项为“None”。
8、设置第二个下拉框的项目为“Ascending”和“Descending”两个项目，即升序和降序排列。
9、选择组合框，设置它的布局为Grid。
如果设计过程中出现错误，可以选择Edit|Undo或者Form|Break Layout，重新进行排列。当然只要看起来不是很难看，也可以是其他的样子，只要易于理解就是ok。
现在加入第二个，第三个关键词：
1、把对话框拖动到足够大。
2、复制第一个组合框，粘贴两次，一次拖动到下面。
3、把复制的两个组合框的title属性为“&Secondary Key”和“Tertiary Key”。
4、在第一个关键词和第二个关键词组合框之间添加一个垂直空白。
5、调整添加的控件。
6、选择这个对话框，降它设置为Grid管理。
7、设置两个垂直空白的sizeHint属性为[20,0]。
按照下图命名每一个控件。命名对话框为sortDialog，窗口标题为“Sort”。
然后设置控件的tab顺序。从上到下点击下拉框，然后点击Ok，Cancel，More按钮。
以上是对话框的设计。然后用Qt Designer建立控件的信号连接。因为我们创建对话框时使用了“Dialog with Buttons Right”模板，Ok和Cancel按钮已经连接到了对话框的accept()和reject()槽函数。连接可以在Qt designer的signal/slot编辑窗口查看。我们需要自己建立的连接是连接More按钮和secondary-GroupBox。将按钮的toggled(bool)信号和组合框的setVisible(bool)连接。选择Edit|Signal/Slots，将编辑状态变为连接态，拖动More按钮到secondary-GroupBox上，弹出信号编辑对话框。
创建一个sort目录，保存对话框文件到sort目录的sortdialog.ui，使用多继承的方式使用这个对话框。
首先新建一个sortdialog.h头文件，代码如下：
#ifndef SORTDIALOG_H
#define SORTDIALOG_H
#include <QDialog>
#include "ui_sortdialog.h"
class SortDialog : public QDialog, public Ui::SortDialog
{
 Q_OBJECT
public:
 SortDialog(QWidget *parent = 0);
 void setColumnRange(QChar first, QChar last);
};
#endif
然后新建sortdialog.cpp源文件：
1 #include <QtGui>
2 #include "sortdialog.h"
3 SortDialog::SortDialog(QWidget *parent)
4 : QDialog(parent)
5 {
6 setupUi(this);
7 secondaryGroupBox->hide();
8 tertiaryGroupBox->hide();
9 layout()->setSizeConstraint(QLayout::SetFixedSize);
10 setColumnRange('A', 'Z');
11 }
12 void SortDialog::setColumnRange(QChar first, QChar last)
13 {
14 primaryColumnCombo->clear();
15 secondaryColumnCombo->clear();
16 tertiaryColumnCombo->clear();
17 secondaryColumnCombo->addItem(tr("None"));
18 tertiaryColumnCombo->addItem(tr("None"));
19 primaryColumnCombo->setMinimumSize(
20 secondaryColumnCombo->sizeHint());
21 QChar ch = first;
22 while (ch <= last) {
23 primaryColumnCombo->addItem(QString(ch));
24 secondaryColumnCombo->addItem(QString(ch));
25 tertiaryColumnCombo->addItem(QString(ch));
26 ch = ch.unicode() + 1;
27 }
28 }
在构造函数中，隐藏了第二个和第三个关键词部分。设置对话框的sizeConstraint的属性为QLayout::setFixedSize，这样用户就不能随便改变对话框的大小。
下面是main.cpp文件：
#include <QApplication>
#include "sortdialog.h"
int main(int argc, char *argv[])
{
 QApplication app(argc, argv);
 SortDialog *dialog = new SortDialog;
 dialog->setColumnRange('C', 'F');
 dialog->show();
 return app.exec();
}
编译运行这个程序，点击More按钮，查看对话框的改变。
另一种可以改变的对话框是多页对话框。这类对话框也可以用两种方式创建。相关的类有QTabWidget，QStackedWidget，QListWidget，QTreeWidget等以后介绍。
```
##2.5动态对话框
```java
动态对话框是在程序运行时用Qt Designer的.ui文件创建。不用uic工具把.ui文件变成等价的c++代码，而是在程序时使用类QUiLoader加载.ui文件，例如下面的代码：
QUiLoader uiLoader;
QFile file("sortdialog.ui");
QWidget *sortDialog = uiLoader.load(&file);
if (sortDialog) {
 ...
}
子控件可以用QObject::findChild<T>()得到
QComboBox *primaryColumnCombo =
 sortDialog->findChild<QComboBox *>("primaryColumnCombo");
if (primaryColumnCombo) {
 ...
}
findChild<T>()是模板成员函数，得到类型为T的给定名字的子控件的指针。由于编译器的原因，用MSVC6是得不到的。如果使用的是MSVC6，那么可以使用全局函数qFindChild<T>()。
QUiLoader类在一个单独的链接库中，如果在一个应用程序中使用了QUiLoader，必须在这个程序的.pro文件中添加下面这样的代码：
CONFIG += uitools
使用动态对话框不用重新编译程序就能够改变对话框的布局。它们可以用来创建“细客户”的程序，只有两个内建的对话框，其他的对话框都是按照不同需要创建的。（这段的翻译有点直，原文如下：Dynamic dialogs make it possible to change the layout of a form without recompiling the application. They can also be used to create thin-client applications, where the executable merely has a front-end form built-in and all other forms are created as required.）
```
##2.6qt提供的控件和对话框类
```java
Qt提供了许多控件和对话框类，可以满足多种情况的需要。这一节将对它们进行介绍。有些特殊的控件如：QMenuBar，QToolBar和QStatusBar主窗口类控件在第三章介绍，QSplitter和QScrollArea在第六章介绍。大部分Qt提供的控件都会在本书中出现。在下面即将介绍的控件中，用透明的方式显示其外观。
Qt提供四种方式的按钮： QPushButton, QToolButton, QCheckBox,和 QRadioButton. QPushButton 和 QToolButton主要用来提供点击动作，可以做为套索按钮（点击时显示按下的状态，再次点击后恢复）。QCheckBox 可以用来表示开关选项。QRadioButtons一般是多个组合起来一起使用，提供一个单一的选择。

Qt提供的容器类控件可以容纳其他的控件。QFrame可以单独使用，可以在其上画直线等，它也被其他许多控件类继承，如QToolBox和QLabel。

QTabWidget 和 QToolBox是多页对话框，每一页都是一个子控件，页数从0开始。 

列表视图一般处理大量数据，经常需要使用滚动条来显示全部内容。滚动条机制的基类是QAbstractScrollArea，是视图类和其他滚动控件的基类。

Qt还提供只显示信息的控件，QLabel是用的最多的，它可以用来显示文本，显示带有html格式的文本，还可以显示图片。
QTextBrowser显示图片，表格，多文本连接等。Qt Assistant就是使用QTextBrowser显示用户文档。

Qt提供这样一些数据输入的控件。QLineEdit只可输入许可器允许的字符。QTextEdit是QAbstractScrollArea的子类，可以输入多行文本。
Qt还提供了多种普通的对话框，可以方便的选择颜色，字体，文件，打印文档等。Windows ，Mac OS X等不同平台上的普通对话框尽可能和平台控件风格一致。 

Qt提供了很多信息显示对话框和错误提示对话框。程序的进行状态可以用QProgressDialog和QProgressBar显示。QInputDialog可以方便的让用户输入一行文本或者数字。
这些控件和对话框提供了很多方便的函数，大部分特殊的要求可以通过设置控件属性或者通过信号和槽连接完成。
有时候有些用户需要从零开始新建一个新自定义控件。在Qt中可以使用所有平台无关的绘制函数。自定义控件还可以集成到Qt Desinger中，象Qt原有提供的控件一样使用。第五章将会介绍怎么创建自定义控件。

第三章 创建主窗口（Creating Main Windows）

这一章介绍如何用qt创建程序的主窗口。最后，读者能够生成一个有着全部菜单，工具条，状态条和许多对话框的完整的用户界面。
应用程序的主窗口是用户界面的框架。SpreadSheet应用程序的主窗口如图所示。这个程序使用了第二章创建的Find，Go-to-Cell和Sort对话框。
很多GUI应用程序都能够处理文件的读写，数据处理等功能。在第四章，我们继续使用SpreadSheet为例子进行说明。
```
