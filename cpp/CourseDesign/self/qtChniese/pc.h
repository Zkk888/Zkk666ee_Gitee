#ifndef PC_H
#define PC_H

#include <qdialog.h>

namespace Ui {
class pc;
}

class pc: public QDialog
{
    Q_OBJECT

public:
    explicit pc(QWidget *parent = Q_NULLPTR);
    ~pc();

    bool eventFilter(QObject *obj, QEvent *event);

private slots:
    void on_pc_exitb_clicked();

    void on_pc_clearb_clicked(); //重新输入

    void on_pc_regb_clicked();

    void timerUpDate();

private:
    Ui::pc *pc_ui;
};

#endif // PC_H
