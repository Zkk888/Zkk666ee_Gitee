#ifndef KEY_H
#define KEY_H
#include <qdialog.h>
#include "pc.h"

namespace Ui {
class key;
}

class key : public QDialog
{
    Q_OBJECT

public:
    explicit key(QWidget *parent = Q_NULLPTR);
    ~key();

    bool eventFilter(QObject *obj, QEvent *event);

private slots:
    void on_kok_clicked(); //确定

    void on_kexit_clicked(); //退出

private:
    Ui::key *key_ui;
    pc pw;
};

#endif // KEY_H
