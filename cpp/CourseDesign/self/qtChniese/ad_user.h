#ifndef AD_USER_H
#define AD_USER_H

#include <qdialog.h>

namespace Ui {
class ad_user;
}

class ad_user : public QDialog
{
    Q_OBJECT

public:
    explicit ad_user(QWidget *parent= Q_NULLPTR);  //不允许隐式生成对象，生成对象必须显式调用构造函数
    ~ad_user();
    void showuser(int begin);     //显示用户信息

    int judge(QString id);        //存放借阅相关信息

    void showmessage(int begin);  //显示用户反馈

    bool eventFilter(QObject *obj, QEvent *event); //事件过滤器

private slots:
    void on_exit_clicked();  //退出槽

    void on_lastpage_clicked(); //上一页用户信息槽

    void on_nextpage_clicked(); //下一页用户信息槽

    void on_okButton_clicked(); //更改人员信息确定槽

    void on_checkBox_clicked();  //提升为管理员槽

    void on_checkBox_2_clicked(); //降级为普通用户槽

    void on_checkBox_3_clicked(); //删除用户槽

    void on_update_clicked();  //刷新人员信息槽

    void on_deleteall_clicked();//删除全部反馈

    void on_deletemessage_clicked();//删除单条反馈

    void on_lsatpagem_clicked();//上一页反馈

    void on_nextpagem_clicked();//下一页反馈

    void timerUpDate();    //时间槽

private:
    Ui::ad_user *ad_user_ui;

};


#endif // AD_USER_H
