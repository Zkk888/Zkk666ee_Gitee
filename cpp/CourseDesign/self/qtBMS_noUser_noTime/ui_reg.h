/********************************************************************************
** Form generated from reading UI file 'reg.ui'
**
** Created by: Qt User Interface Compiler version 5.13.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REG_H
#define UI_REG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>

QT_BEGIN_NAMESPACE

class Ui_reg
{
public:
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QTextEdit *logid;
    QTextEdit *email;
    QTextEdit *phone;
    QPushButton *regb;
    QPushButton *clearb;
    QLineEdit *logkey;
    QLineEdit *logkeysure;
    QFrame *frame;
    QFrame *frame_2;
    QPushButton *exitb;

    void setupUi(QDialog *reg)
    {
        if (reg->objectName().isEmpty())
            reg->setObjectName(QString::fromUtf8("reg"));
        reg->resize(537, 377);
        reg->setMinimumSize(QSize(537, 377));
        reg->setMaximumSize(QSize(537, 377));
        reg->setModal(true);
        label = new QLabel(reg);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(110, 101, 81, 21));
        label_2 = new QLabel(reg);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(110, 141, 71, 21));
        label_3 = new QLabel(reg);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(90, 181, 91, 21));
        label_4 = new QLabel(reg);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(90, 221, 91, 21));
        label_5 = new QLabel(reg);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(110, 261, 54, 21));
        logid = new QTextEdit(reg);
        logid->setObjectName(QString::fromUtf8("logid"));
        logid->setGeometry(QRect(190, 100, 161, 31));
        email = new QTextEdit(reg);
        email->setObjectName(QString::fromUtf8("email"));
        email->setGeometry(QRect(190, 220, 161, 31));
        phone = new QTextEdit(reg);
        phone->setObjectName(QString::fromUtf8("phone"));
        phone->setGeometry(QRect(190, 260, 161, 31));
        regb = new QPushButton(reg);
        regb->setObjectName(QString::fromUtf8("regb"));
        regb->setGeometry(QRect(280, 322, 91, 41));
        clearb = new QPushButton(reg);
        clearb->setObjectName(QString::fromUtf8("clearb"));
        clearb->setGeometry(QRect(130, 322, 91, 41));
        logkey = new QLineEdit(reg);
        logkey->setObjectName(QString::fromUtf8("logkey"));
        logkey->setGeometry(QRect(190, 140, 161, 31));
        logkeysure = new QLineEdit(reg);
        logkeysure->setObjectName(QString::fromUtf8("logkeysure"));
        logkeysure->setGeometry(QRect(190, 180, 161, 31));
        frame = new QFrame(reg);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(0, 0, 541, 381));
        frame->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/reg.png);"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        frame_2 = new QFrame(frame);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setGeometry(QRect(10, 10, 45, 45));
        frame_2->setMinimumSize(QSize(45, 45));
        frame_2->setMaximumSize(QSize(45, 45));
        frame_2->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/lms.ico);"));
        frame_2->setFrameShape(QFrame::StyledPanel);
        frame_2->setFrameShadow(QFrame::Raised);
        exitb = new QPushButton(frame);
        exitb->setObjectName(QString::fromUtf8("exitb"));
        exitb->setGeometry(QRect(480, 20, 20, 20));
        exitb->setMinimumSize(QSize(20, 20));
        exitb->setMaximumSize(QSize(20, 20));
        exitb->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/20080528160815502.gif);"));
        frame->raise();
        label->raise();
        label_2->raise();
        label_3->raise();
        label_4->raise();
        label_5->raise();
        logid->raise();
        email->raise();
        phone->raise();
        regb->raise();
        clearb->raise();
        logkey->raise();
        logkeysure->raise();
        QWidget::setTabOrder(logid, logkey);
        QWidget::setTabOrder(logkey, logkeysure);
        QWidget::setTabOrder(logkeysure, email);
        QWidget::setTabOrder(email, phone);
        QWidget::setTabOrder(phone, clearb);
        QWidget::setTabOrder(clearb, regb);
        QWidget::setTabOrder(regb, exitb);

        retranslateUi(reg);

        QMetaObject::connectSlotsByName(reg);
    } // setupUi

    void retranslateUi(QDialog *reg)
    {
        reg->setWindowTitle(QCoreApplication::translate("reg", "\346\254\242\350\277\216\346\263\250\345\206\214\346\202\272\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        label->setText(QCoreApplication::translate("reg", "<html><head/><body><p><span style=\" font-size:12pt; font-weight:600;\">\347\224\250\346\210\267\345\220\215</span></p></body></html>", nullptr));
        label_2->setText(QCoreApplication::translate("reg", "<html><head/><body><p><span style=\" font-size:12pt; font-weight:600;\">\345\257\206\347\240\201</span></p></body></html>", nullptr));
        label_3->setText(QCoreApplication::translate("reg", "<html><head/><body><p><span style=\" font-size:12pt; font-weight:600;\">\347\241\256\350\256\244\345\257\206\347\240\201</span></p></body></html>", nullptr));
        label_4->setText(QCoreApplication::translate("reg", "<html><head/><body><p><span style=\" font-size:12pt; font-weight:600;\">\347\224\265\345\255\220\351\202\256\344\273\266</span></p></body></html>", nullptr));
        label_5->setText(QCoreApplication::translate("reg", "<html><head/><body><p><span style=\" font-size:12pt; font-weight:600;\">\347\224\265\350\257\235</span></p></body></html>", nullptr));
        logid->setHtml(QCoreApplication::translate("reg", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'SimSun';\"><br /></p></body></html>", nullptr));
        regb->setText(QCoreApplication::translate("reg", "\347\241\256\345\256\232\346\263\250\345\206\214", nullptr));
        clearb->setText(QCoreApplication::translate("reg", "\351\207\215\346\226\260\350\276\223\345\205\245", nullptr));
        logkey->setText(QString());
        exitb->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class reg: public Ui_reg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REG_H
