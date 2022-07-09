#ifndef BOOK_H
#define BOOK_H
#include <qdialog.h>

namespace Ui {
class book;
}

class book : public QDialog
{
    Q_OBJECT

public:
    explicit book(QWidget *parent = Q_NULLPTR);
    ~book();
    void tableshow(int begin);  //书籍信息
    void tableshow2(int begin); //临时存放书籍信息
    bool eventFilter(QObject *obj, QEvent *event);


private slots:
    void on_add_clicked();   //添加槽

    void on_bexit_clicked();  //更新槽

    void on_freshen_clicked();  //刷新槽

    void on_delete_2_clicked();  //删除槽

    void on_pushButton_2_clicked();

    void on_nextpage_clicked(); //下一页槽

    void on_lastpage_clicked(); //上一页槽

    void on_end_clicked();  //首页槽

    void on_begin_clicked();  //尾页槽

    void on_seek_clicked();  //查找槽

    void timerUpDate();

private:
    Ui::book *book_ui;

};


#endif // BOOK_H
