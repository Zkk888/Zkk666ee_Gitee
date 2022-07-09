#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <qmainwindow.h>
#include "reg.h"
#include "reader.h"
#include "admin.h"
#include "head.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent= Q_NULLPTR );
    ~MainWindow();
private slots:
    void on_logbutton_clicked();  //登录槽
    void on_regbutton_clicked();//注册槽
    void on_exitButton_clicked();//退出槽

private:
    Ui::MainWindow *ui;
    reg regw;
    reader re;
    admin ad;
};

#endif // MAINWINDOW_H
