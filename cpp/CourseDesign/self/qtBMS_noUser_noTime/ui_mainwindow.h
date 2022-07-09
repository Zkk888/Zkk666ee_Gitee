/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.13.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QLabel *label;
    QLabel *label_2;
    QPushButton *logbutton;
    QLineEdit *logkey;
    QLineEdit *logid;
    QCheckBox *remember;
    QFrame *frame;
    QPushButton *exitButton;
    QPushButton *regbutton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(372, 329);
        MainWindow->setMinimumSize(QSize(372, 329));
        MainWindow->setMaximumSize(QSize(372, 329));
#if QT_CONFIG(whatsthis)
        MainWindow->setWhatsThis(QString::fromUtf8(""));
#endif // QT_CONFIG(whatsthis)
        MainWindow->setStyleSheet(QString::fromUtf8(""));
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        label = new QLabel(centralWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(30, 90, 71, 31));
        label->setStyleSheet(QString::fromUtf8(""));
        label_2 = new QLabel(centralWidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(30, 170, 51, 21));
        label_2->setStyleSheet(QString::fromUtf8(""));
        logbutton = new QPushButton(centralWidget);
        logbutton->setObjectName(QString::fromUtf8("logbutton"));
        logbutton->setGeometry(QRect(240, 260, 75, 23));
        logbutton->setStyleSheet(QString::fromUtf8("background-color: rgb(226, 226, 226);"));
        logkey = new QLineEdit(centralWidget);
        logkey->setObjectName(QString::fromUtf8("logkey"));
        logkey->setGeometry(QRect(30, 210, 291, 31));
        logkey->setStyleSheet(QString::fromUtf8(""));
        logid = new QLineEdit(centralWidget);
        logid->setObjectName(QString::fromUtf8("logid"));
        logid->setGeometry(QRect(30, 130, 291, 31));
        logid->setStyleSheet(QString::fromUtf8(""));
        remember = new QCheckBox(centralWidget);
        remember->setObjectName(QString::fromUtf8("remember"));
        remember->setGeometry(QRect(30, 250, 111, 21));
        remember->setStyleSheet(QString::fromUtf8("font: 75 9pt \"Adobe \347\271\201\351\273\221\351\253\224 Std B\";"));
        frame = new QFrame(centralWidget);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setEnabled(true);
        frame->setGeometry(QRect(0, 0, 371, 331));
        frame->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/1234.png);"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        exitButton = new QPushButton(frame);
        exitButton->setObjectName(QString::fromUtf8("exitButton"));
        exitButton->setGeometry(QRect(330, 10, 20, 20));
        exitButton->setMinimumSize(QSize(20, 20));
        exitButton->setMaximumSize(QSize(20, 20));
        exitButton->setStyleSheet(QString::fromUtf8("background-image: url(:/new/mainwindow/20080528160815502.gif);\n"
"background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 rgba(255, 255, 255, 0));"));
        regbutton = new QPushButton(centralWidget);
        regbutton->setObjectName(QString::fromUtf8("regbutton"));
        regbutton->setGeometry(QRect(310, 300, 41, 21));
        regbutton->setStyleSheet(QString::fromUtf8("background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 rgba(255, 255, 255, 0));\n"
"color: rgb(85, 170, 0);"));
        MainWindow->setCentralWidget(centralWidget);
        frame->raise();
        label->raise();
        label_2->raise();
        logbutton->raise();
        logkey->raise();
        logid->raise();
        remember->raise();
        regbutton->raise();
        QWidget::setTabOrder(logid, logkey);
        QWidget::setTabOrder(logkey, logbutton);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\254\242\350\277\216\344\275\277\347\224\250\345\233\276\344\271\246\351\246\206\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p><span style=\" font-size:14pt; font-weight:600;\"> \347\224\250\346\210\267\345\220\215</span></p></body></html>", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p><span style=\" font-size:14pt; font-weight:600;\"> \345\257\206\347\240\201</span></p></body></html>", nullptr));
        logbutton->setText(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225", nullptr));
        remember->setText(QCoreApplication::translate("MainWindow", "\350\256\260\344\275\217\346\210\221", nullptr));
        exitButton->setText(QString());
        regbutton->setText(QCoreApplication::translate("MainWindow", "\346\263\250\345\206\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
