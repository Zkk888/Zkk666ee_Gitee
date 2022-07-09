        ##图形界面、
```java
//预热
//f.setVisible(true); 会对所有的组件进行渲染，所以一定要放在最后面
package gui;
 
import javax.swing.JButton;
import javax.swing.JFrame;
 
public class TestGUI {
    public static void main(String[] args) {
        // 主窗体
        JFrame f = new JFrame("LoL");
 
        // 主窗体设置大小
        f.setSize(400, 300);
 
        // 主窗体设置位置
        f.setLocation(200, 200);
 
        // 主窗体中的组件设置为绝对定位
        f.setLayout(null);
 
        // 按钮组件
        JButton b = new JButton("一键秒对方基地挂");
 
        // 同时设置组件的大小和位置
        b.setBounds(50, 50, 280, 30);
 
        // 把按钮加入到主窗体中
        f.add(b);
 
        // 关闭窗体的时候，退出程序
        f.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        // 让窗体变得可见
        f.setVisible(true);
 
    }
}
```
***
###事件监听
```java
1.按钮监听
    //创建一个匿名类
    //实现ActionListener接口，
    //当按钮被点击时，actionPerformed方法就会被调用
2.键盘监听 
        // 键盘监听器： KeyListener
        // keyPressed 代表 键被按下
        // keyReleased 代表 键被弹起
        // keyTyped 代表 一个按下弹起的组合动作
        // KeyEvent.getKeyCode() 可以获取当前点下了哪个键
3.鼠标监听
        // MouseListener 鼠标监听器
        // mouseReleased 鼠标释放
        // mousePressed 鼠标按下
        // mouseExited 鼠标退出
        // mouseEntered 鼠标进入
        // mouseClicked 鼠标点击
4.适配器（回顾适配器）
        // MouseAdapter 鼠标监听适配器
        // 一般说来在写监听器的时候，会实现MouseListener。
        // 但是MouseListener里面有很多方法实际上都没有用到，比如mouseReleased ，mousePressed，mouseExited等等。
        // 这个时候就可以使用 鼠标监听适配器，MouseAdapter 只需要重写必要的方法即可。
```
***
###容器
####容器是用来存放按钮，输入框等组件的。
####窗体型容器有两个，一个是JFrame,一个是JDialog
```java
1.JFrame是最常用的窗体型容器，默认情况下，在右上角有最大化最小化按钮
2.JDialog也是窗体型容器，右上角没有最大和最小化按钮
3.模态JDialog:当一个对话框被设置为模态的时候，其背后的父窗体，是不能被激活的，除非该对话框被关闭(即只能与弹出的模态对话文本框交互，不能与背景页面交互的对话框)
4.通过调用方法 setResizable(false); 做到窗体大小不可变化
```
***
###布局器
####顾名思义
```java
1.绝对定位就是指不使用布局器，组件的位置和大小需要单独指定
2.设置布局器为FlowLayout,顺序布局器
  容器上的组件水平摆放
  加入到容器即可，无需单独指定大小和位置
3.设置布局器为BorderLayout
  容器上的组件按照上北 下南 左西 右东 中的顺序摆放
4.GridLayout，即网格布局器
5.可以通过setPreferredSize，向布局器建议该组件显示的大小.
   //注 只对部分布局器起作用，比如FlowLayout可以起作用。 比如GridLayout就不起作用，因为网格布局器必须对齐
6.
```
***
###组件
JAVA的图形界面下有两组控件，一组是awt,一组是swing。
一般都是使用swing
```java
1.JLabel用于显示文字
2.使用JLabel显示图片
3.JButton 普通按钮
4.复选框：
        JCheckBox 复选框
        使用isSelected来获取是否选中了  
5.单选框：
        JRadioButton 单选框
        使用isSelected来获取是否选中了
        (为了实现只能选中一个，还需要用到ButtonGroup)
6.ButtonGroup 对按钮进行分组，把不同的按钮，放在同一个分组里 
        ，同一时间，只有一个 按钮 会被选中
7.JComboBox 下拉框
  使用getSelectedItem来获取被选中项
  使用setSelectedItem() 来指定要选中项
8.JOptionPane 用于弹出对话框:
        JOptionPane.showConfirmDialog(f, "是否 使用外挂 ？");
        表示询问，第一个参数是该对话框以哪个组件对齐
        JOptionPane.showInputDialog(f, "请输入yes，表明使用外挂后果自负");
        接受用户的输入
        JOptionPane.showMessageDialog(f, "你使用外挂被抓住！ 罚拣肥皂3次！");
        显示消息
9:文本框：
        JTextField 输入框
        setText 设置文本
        getText 获取文本
        JTextField 是单行文本框，如果要输入多行数据，请使用JTextArea
        tfPassword.grabFocus(); 表示让密码输入框获取焦点
10.JPasswordField 密码框
        与文本框不同，获取密码框里的内容，推荐使用getPassword，该方法会返回一个字符数组，而非字符串
11.JTextArea：文本域。
        和文本框JTextField不同的是，文本域可以输入多行数据
        如果要给文本域初始文本，通过\n来实现换行效果
        JTextArea通常会用到append来进行数据追加
        如果文本太长，会跑出去，可以通过setLineWrap(true) 来做到自动换行
12.进度条： JProgressBar
13.JFileChooser 表示文件选择器
        使用FileFilter用于仅选择.txt文件
        fc.showOpenDialog(); 用于打开文件
        fc.showSaveDialog(); 用于保存文件
```
***
###面板
```java
1.JPanel即为基本面板
        面板和JFrame一样都是容器，不过面板一般用来充当中间容器，把组件放在面板上，然后再把面板放在窗体上。
        一旦移动一个面板，其上面的组件，就会全部统一跟着移动，采用这种方式，便于进行整体界面的设计
2.JFrame上有一层面板，叫做ContentPane
        平时通过f.add()向JFrame增加组件，其实是向JFrame上的 ContentPane加东西
3.创建一个水平JSplitPane，左边是pLeft,右边是pRight
4.使用带滚动条的面板有两种方式
        1. 在创建JScrollPane，把组件作为参数传进去
        JScrollPane sp = new JScrollPane(ta);
        2. 希望带滚动条的面板显示其他组件的时候，调用setViewportView
        sp.setViewportView(ta);
5.TabbedPanel : JTabbedPane（多页）
6.CardLayerout 布局器
        很像TabbedPanel ，在本例里面上面是一个下拉框，下面是一个CardLayerout 的JPanel
        这个JPanel里有两个面板，可以通过CardLayerout方便的切换
        
————————————————————————————————————————————————————————————————————————————

1.菜单：JMenuBar，JMenu
2.菜单项：JMenu.add()
3.工具栏： JToolBar
4.给按钮设置提示信息
        b1.setToolTipText("坑爹英雄");
5.默认情况下 工具栏可以通过鼠标拖动
        禁止： setFloatable(false);
```
***
###表格
```java
JTable
1.显示一个Table需要两组数据
        1. 一维数组： String[]columnNames 表示表格的标题
        2. 二维数组： String[][] heros 表格中的内容
        默认情况下，表格的标题是不会显示出来了，除非使用了JScrollPane
2.JScrollPane: 带滚动条的Panel
        把table放进去就可以看到table的title
        同样的把textarea放进去，并且textarea内容够长的话，就会看到滚动条
3.列宽
        t.getColumnModel().getColumn(0).setPreferredWidth(10);
4.使用TableModel的方式存放Table需要显示的数据
        HeroTableModel 继承AbstractTableModel ，进而实现了接口TableModel
        在HeroTableModel 中提供一个table显示需要的所有信息
        1. getRowCount 返回一共有多少行
        2. getColumnCount 返回一共有多少列
        3. getColumnName 每一列的名字
        4. isCellEditable 单元格是否可以修改
        5. getValueAt 每一个单元格里的值
        当图形界面需要渲染第一个单元格的数据的时候，就会调用方法TabelModel的getValueAt(0,0) ，把返回值拿到并显示
5.在使用TableModel之前，是使用
        String[] columnNames =。。。
        String[][] heros = 。。。
        JTable t = new JTable(heros, columnNames);
        这样的风格创建一个JTable的
        所以实际上调用的是如下的构造方法：
        JTable(Object[][] rowData, Object[] columnNames)
        而在JTable的的源代码中，它就会根据rowData和columnNames去创建一个TableModel对象
--------------------------------------------------------------------------------------
6.通过TableModel与DAO结合显示数据库中Hero信息。
        DAO使用HeroDAO
        在TableModel中，使用从DAO返回的List作为TableModel的数据
        只需要修改HeroTableModel，无需修改TestGUI。 这正好演绎了Model设计思想中的数据分离的好处，当只需要数据发生变化的时候，修改Model即可，界面GUI部分，不需要做任何改动
7.通过table可以获取一个 TableSelectionModel，专门用于监听jtable选中项的变化
8.更新table
9.输入项验证
10.     table初始化后，应该默认选中第一行
        增加数据后，也应该选中新增的这一条
```
***
###日期控件
```java
1.使用 datepicker.jar 包，有一个缺点，不能设置时间，只能在创建控件的时候传入指定日期。
        需要设置日期，请使用JXDatePicker
2.本例使用 包swingx-core-1.6.2.jar，界面比较简约，可以设置日期
```
***
###Swing线程
```java
1.初始化线程
2.事件调度线程
3.长耗时任务线程

1.Swing中的 事件调度线程被设计成为了单线程模式，即只有一个线程在负责事件的响应工作。
2.创建和显示界面的工作，最好也交给事件调度线程，这样就保证了只有一个线程在访问这些组件
        SwingUtilities.invokeLater(new Runnable() {
        public void run() {
        new TestFrame().setVisible(true);
        }
        });
        像这样，new TestFrame().setVisible(true); 这段代码就是在事件调度线程中执行了。
        还可以使用SwingUtilities.isEventDispatchThread()来判断当前线程是否是事件调度线程
3.可以借助SwingUtilities.isEventDispatchThread() 确认，是事件调度线程在执行相应的代码
4.长耗时任务：
        Swing提供了一个SwingWorker类来解决。 SwingWorker是一个抽象类，为了使用，必须实现方法 doInBackground，在doInBackground中，就可以编写我们的任务，然后执行SwingWorker的execute方法，放在专门的工作线程中去运行。

        SwingWorker worker = new SwingWorker() {
            protected Object doInBackground() throws Exception {
        //长耗时任务
        return null;
        }
        };
        worker.execute();


        SwingWorker又是如何工作的呢？
        当SwingWorker执行execute的时候，调用默认有10根线程的线程池，执行doInBackground中的代码，通过如下代码，可以获知执行当前SwingWorder的线程名称

        System.out.println("执行这个SwingWorder的线程是：" + Thread.currentThread().getName());
5.设置皮肤
        javax.swing.UIManager.setLookAndFeel("com.birosoft.liquid.LiquidLookAndFeel");
```
