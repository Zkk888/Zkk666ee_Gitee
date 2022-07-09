#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <qmessagebox.h>
#include <qstring.h>
#include <qfile.h>
#include "head.h"
#include <qtextstream.h>
#include "reg.h"

informationforuser infor3,infor4;

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //--------------------------------------------------------------
    ui->logkey->setEchoMode(QLineEdit::Password);//密码模式
    setWindowFlags(Qt::FramelessWindowHint);   //无边框窗口
    ui->regbutton->setFlat(true);//无边框
    ui->exitButton->setFlat(true);//无边框
    this->setAttribute(Qt::WA_TranslucentBackground, true);//窗口透明
    //--------------------------------------------------------------
    QString rememberid;
    QFile file2("dat\\LoginDefault.dat");
    if(!file2.open(QIODevice::ReadOnly )){
            QMessageBox::warning(this,tr("Warning"),tr("登陆界面默认显示账号文件无法打开."),QMessageBox::Yes);
    }
    else
    {
        QTextStream in(&file2);
        in>>rememberid;
        ui->logid->setText(rememberid);   //默认显示管理员账号
        file2.close();
    }
    //--------------------------------------------------------------

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_logbutton_clicked()
{
    QFile file("dat\\data.dat");
    QFile file2("dat\\LoginDefault.dat");
    QTextStream in(&file);
    int b=0;                             //判断账号或密码输入是否正确
    infor3.id=ui->logid->text();
    infor3.key=ui->logkey->text();
    //--------------------------------------------------------------
    QFile fi("dat\\TempLoginId.dat");
    if(!fi.open(QIODevice::WriteOnly )){
            QMessageBox::warning(this,tr("Warning"),tr("临时存放登录账号文件无法打开."),QMessageBox::Yes);
    }
    else
    {
        QTextStream out(&fi);
        out<<infor3.id;
        fi.close();
    }
    //--------------------------------------------------------------
    if(infor3.id==nullptr||infor3.key==nullptr  )
    {
        QMessageBox::warning(this,tr("Warning"),tr("请输入账号和密码."),QMessageBox::Yes);
        b=1;
    }
    else if(!file.open(QIODevice::ReadOnly )){
        QMessageBox::warning(this,tr("Warning"),tr("人员信息文件无法打开."),QMessageBox::Yes);
    }
    else
    {
        while(!in.atEnd())
        {
            in>>infor4.id;
            in>>infor4.key;
            in>>infor4.email;
            in>>infor4.phone;
            in>>infor4.code;  //判断是管理员还是用户
            //-------------------------------------------
            QByteArray ba = infor4.code.toLatin1();
            const char *c = ba.data();
            //-------------------------------------------
            if(infor4.id==infor3.id&&infor4.key==infor3.key)
            {
                if(ui->remember->isChecked())  //记住人员被点击
                {
                    if(!file2.open(QIODevice::WriteOnly )){
                            QMessageBox::warning(this,tr("Warning"),tr("登陆界面默认显示账号文件无法打开."),QMessageBox::Yes);
                    }
                    else
                    {
                        QTextStream out(&file2);  //将记住人员的账号输入到登陆界面默认显示账号文件
                        out<<infor3.id;
                        file2.close();
                    }
                }


                if(*c=='1')
                {
                    hide(); //隐藏窗口
                    ad.show();    //管理员界面
                    b=1;
                    break;
                }
                else
                {
                    hide(); //隐藏窗口
                    re.show();    //用户界面
                    b=1;
                    break;
                }
            }
        }
    }
    //--------------------------------------------------------------

    if(b==0){
        QMessageBox::warning(this,tr("Warning"),tr("账号或者密码错误!"),QMessageBox::Yes);

        //如果不正确，弹出警告对话框
        ui->logid->clear();//清空用户名输入框
        ui->logkey->clear();//清空密码输入框
        ui->logid->setFocus();//将光标转到用户名输入框
    }

}

void MainWindow::on_regbutton_clicked()
{
    regw.show();
}

void MainWindow::on_exitButton_clicked()
{
   close();
}
