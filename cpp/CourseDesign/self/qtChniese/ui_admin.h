/********************************************************************************
** Form generated from reading UI file 'admin.ui'
**
** Created by: Qt User Interface Compiler version 5.13.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADMIN_H
#define UI_ADMIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCalendarWidget>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_admin
{
public:
    QLabel *label;
    QCalendarWidget *calendarWidget;
    QPushButton *adpchange;
    QPushButton *adbchange;
    QPushButton *aduchange;
    QPushButton *lend;
    QFrame *frame;
    QPushButton *adexit;
    QLabel *time;
    QLabel *label_2;

    void setupUi(QDialog *admin)
    {
        if (admin->objectName().isEmpty())
            admin->setObjectName(QString::fromUtf8("admin"));
        admin->resize(621, 296);
        admin->setMinimumSize(QSize(621, 296));
        admin->setMaximumSize(QSize(621, 296));
        label = new QLabel(admin);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 10, 241, 31));
        calendarWidget = new QCalendarWidget(admin);
        calendarWidget->setObjectName(QString::fromUtf8("calendarWidget"));
        calendarWidget->setGeometry(QRect(10, 60, 361, 211));
        adpchange = new QPushButton(admin);
        adpchange->setObjectName(QString::fromUtf8("adpchange"));
        adpchange->setGeometry(QRect(390, 80, 141, 31));
        adpchange->setStyleSheet(QString::fromUtf8("background-color: rgb(203, 203, 203);"));
        adbchange = new QPushButton(admin);
        adbchange->setObjectName(QString::fromUtf8("adbchange"));
        adbchange->setGeometry(QRect(390, 132, 141, 31));
        adbchange->setStyleSheet(QString::fromUtf8("background-color: rgb(202, 202, 202);"));
        aduchange = new QPushButton(admin);
        aduchange->setObjectName(QString::fromUtf8("aduchange"));
        aduchange->setGeometry(QRect(390, 180, 141, 31));
        aduchange->setStyleSheet(QString::fromUtf8("background-color: rgb(202, 202, 202);"));
        lend = new QPushButton(admin);
        lend->setObjectName(QString::fromUtf8("lend"));
        lend->setGeometry(QRect(390, 230, 141, 31));
        lend->setStyleSheet(QString::fromUtf8("background-color: rgb(202, 202, 202);"));
        frame = new QFrame(admin);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(0, 0, 621, 301));
        frame->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/admin.png);"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        adexit = new QPushButton(frame);
        adexit->setObjectName(QString::fromUtf8("adexit"));
        adexit->setGeometry(QRect(570, 10, 20, 20));
        adexit->setMinimumSize(QSize(20, 20));
        adexit->setMaximumSize(QSize(20, 20));
        adexit->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/20080528160815502.gif);"));
        time = new QLabel(frame);
        time->setObjectName(QString::fromUtf8("time"));
        time->setGeometry(QRect(360, 10, 121, 31));
        label_2 = new QLabel(frame);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(270, 10, 81, 31));
        adexit->raise();
        label_2->raise();
        time->raise();
        frame->raise();
        label->raise();
        calendarWidget->raise();
        adpchange->raise();
        adbchange->raise();
        aduchange->raise();
        lend->raise();

        retranslateUi(admin);

        QMetaObject::connectSlotsByName(admin);
    } // setupUi

    void retranslateUi(QDialog *admin)
    {
        admin->setWindowTitle(QCoreApplication::translate("admin", "\347\256\241\347\220\206\345\221\230\347\225\214\351\235\242", nullptr));
        label->setText(QCoreApplication::translate("admin", "<html><head/><body><p><span style=\" font-size:14pt; font-weight:600;\">\346\254\242\350\277\216\347\256\241\347\220\206\345\221\230\344\275\277\347\224\250\346\234\254\347\263\273\347\273\237</span></p></body></html>", nullptr));
        adpchange->setText(QCoreApplication::translate("admin", "\344\277\256\346\224\271\344\270\252\344\272\272\344\277\241\346\201\257", nullptr));
        adbchange->setText(QCoreApplication::translate("admin", "\346\237\245\350\257\242\344\277\256\346\224\271\346\233\264\346\226\260\344\271\246\347\233\256", nullptr));
        aduchange->setText(QCoreApplication::translate("admin", "\346\237\245\350\257\242\345\222\214\346\233\264\346\224\271\347\224\250\346\210\267\344\277\241\346\201\257", nullptr));
        lend->setText(QCoreApplication::translate("admin", "\344\271\246\347\261\215\345\200\237\351\230\205\347\256\241\347\220\206", nullptr));
        adexit->setText(QString());
        time->setText(QCoreApplication::translate("admin", "TextLabel", nullptr));
        label_2->setText(QCoreApplication::translate("admin", "<html><head/><body><p><span style=\" font-size:14pt; font-weight:600;\">\344\273\212\345\244\251\346\230\257\357\274\232</span></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class admin: public Ui_admin {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADMIN_H
