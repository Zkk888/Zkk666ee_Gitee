#ifndef ADMIN_H
#define ADMIN_H
#include <qdialog.h>
#include "key.h"
#include "book.h"
#include "bookl.h"
#include "ad_user.h"


namespace Ui {
class admin;
}

class admin : public QDialog
{
    Q_OBJECT

public:
    explicit admin(QWidget *parent = Q_NULLPTR);
    ~admin();
    bool eventFilter(QObject *obj, QEvent *event);

private slots:
    void on_adexit_clicked();  //退出槽

    void on_adpchange_clicked(); //修改个人信息槽

    void on_adbchange_clicked(); //修改书籍信息槽

    void on_lend_clicked();  //借阅槽

    void on_aduchange_clicked(); //修改用户信息槽

    void timerUpDate();
    void timerStart();

private:
    Ui::admin *admin_ui;
    key kw;
    book bw;
    bookl blw;
    ad_user adw;
};


#endif // ADMIN_H
