/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QWidget *widget;
    QGridLayout *gridLayout_2;
    QGroupBox *groupBox_show;
    QGridLayout *gridLayout_3;
    QLabel *LabelImg;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBoxsetPara;
    QGridLayout *gridLayout_4;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLineEdit *lineEdit_ImgPath;
    QPushButton *btn_openFile;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label;
    QComboBox *comboBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QLineEdit *lineEdit_Rows;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_4;
    QLineEdit *lineEdit_Cols;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer;
    QPushButton *btn_Run;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_6;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_5;
    QLineEdit *lineEdit_imgTest;
    QPushButton *btn_openTestImg;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *btn_runTestImg;
    QGroupBox *groupBox_Info;
    QGridLayout *gridLayout_5;
    QTextEdit *textEdit;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        gridLayout_2 = new QGridLayout(widget);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        groupBox_show = new QGroupBox(widget);
        groupBox_show->setObjectName(QString::fromUtf8("groupBox_show"));
        gridLayout_3 = new QGridLayout(groupBox_show);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        LabelImg = new QLabel(groupBox_show);
        LabelImg->setObjectName(QString::fromUtf8("LabelImg"));
        LabelImg->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 0, 0);"));

        gridLayout_3->addWidget(LabelImg, 0, 0, 1, 1);


        gridLayout_2->addWidget(groupBox_show, 0, 0, 1, 1);


        gridLayout->addWidget(widget, 0, 0, 1, 1);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        groupBoxsetPara = new QGroupBox(centralwidget);
        groupBoxsetPara->setObjectName(QString::fromUtf8("groupBoxsetPara"));
        gridLayout_4 = new QGridLayout(groupBoxsetPara);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_2 = new QLabel(groupBoxsetPara);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);

        lineEdit_ImgPath = new QLineEdit(groupBoxsetPara);
        lineEdit_ImgPath->setObjectName(QString::fromUtf8("lineEdit_ImgPath"));
        lineEdit_ImgPath->setEnabled(false);

        horizontalLayout->addWidget(lineEdit_ImgPath);

        btn_openFile = new QPushButton(groupBoxsetPara);
        btn_openFile->setObjectName(QString::fromUtf8("btn_openFile"));

        horizontalLayout->addWidget(btn_openFile);


        gridLayout_4->addLayout(horizontalLayout, 0, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label = new QLabel(groupBoxsetPara);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_5->addWidget(label);

        comboBox = new QComboBox(groupBoxsetPara);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));

        horizontalLayout_5->addWidget(comboBox);


        gridLayout_4->addLayout(horizontalLayout_5, 1, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(groupBoxsetPara);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_2->addWidget(label_3);

        lineEdit_Rows = new QLineEdit(groupBoxsetPara);
        lineEdit_Rows->setObjectName(QString::fromUtf8("lineEdit_Rows"));

        horizontalLayout_2->addWidget(lineEdit_Rows);


        gridLayout_4->addLayout(horizontalLayout_2, 2, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_4 = new QLabel(groupBoxsetPara);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_3->addWidget(label_4);

        lineEdit_Cols = new QLineEdit(groupBoxsetPara);
        lineEdit_Cols->setObjectName(QString::fromUtf8("lineEdit_Cols"));

        horizontalLayout_3->addWidget(lineEdit_Cols);


        gridLayout_4->addLayout(horizontalLayout_3, 3, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer);

        btn_Run = new QPushButton(groupBoxsetPara);
        btn_Run->setObjectName(QString::fromUtf8("btn_Run"));

        horizontalLayout_4->addWidget(btn_Run);


        gridLayout_4->addLayout(horizontalLayout_4, 4, 0, 1, 1);


        verticalLayout_2->addWidget(groupBoxsetPara);

        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_6 = new QGridLayout(groupBox);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_6->addWidget(label_5);

        lineEdit_imgTest = new QLineEdit(groupBox);
        lineEdit_imgTest->setObjectName(QString::fromUtf8("lineEdit_imgTest"));
        lineEdit_imgTest->setEnabled(false);

        horizontalLayout_6->addWidget(lineEdit_imgTest);

        btn_openTestImg = new QPushButton(groupBox);
        btn_openTestImg->setObjectName(QString::fromUtf8("btn_openTestImg"));

        horizontalLayout_6->addWidget(btn_openTestImg);


        gridLayout_6->addLayout(horizontalLayout_6, 0, 0, 1, 2);

        horizontalSpacer_2 = new QSpacerItem(128, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_6->addItem(horizontalSpacer_2, 1, 0, 1, 1);

        btn_runTestImg = new QPushButton(groupBox);
        btn_runTestImg->setObjectName(QString::fromUtf8("btn_runTestImg"));

        gridLayout_6->addWidget(btn_runTestImg, 1, 1, 1, 1);


        verticalLayout_2->addWidget(groupBox);

        groupBox_Info = new QGroupBox(centralwidget);
        groupBox_Info->setObjectName(QString::fromUtf8("groupBox_Info"));
        gridLayout_5 = new QGridLayout(groupBox_Info);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        textEdit = new QTextEdit(groupBox_Info);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));

        gridLayout_5->addWidget(textEdit, 0, 0, 1, 1);


        verticalLayout_2->addWidget(groupBox_Info);


        gridLayout->addLayout(verticalLayout_2, 0, 1, 1, 1);

        gridLayout->setColumnStretch(0, 7);
        gridLayout->setColumnStretch(1, 3);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 17));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        groupBox_show->setTitle(QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\346\230\276\347\244\272", nullptr));
        LabelImg->setText(QString());
        groupBoxsetPara->setTitle(QCoreApplication::translate("MainWindow", "\345\217\202\346\225\260\350\256\276\347\275\256", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\350\267\257\345\276\204\357\274\232", nullptr));
        btn_openFile->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\346\240\274\345\274\217\357\274\232", nullptr));
        comboBox->setItemText(0, QCoreApplication::translate("MainWindow", ".jpg", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("MainWindow", ".jpeg", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("MainWindow", ".png", nullptr));
        comboBox->setItemText(3, QCoreApplication::translate("MainWindow", ".bmp", nullptr));

        label_3->setText(QCoreApplication::translate("MainWindow", "\350\241\214\347\202\271\346\225\260\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\345\210\227\347\202\271\346\225\260\357\274\232", nullptr));
        btn_Run->setText(QCoreApplication::translate("MainWindow", "\346\211\247\350\241\214", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "\346\240\241\345\207\206\345\233\276\345\203\217", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\350\267\257\345\276\204\357\274\232", nullptr));
        btn_openTestImg->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200", nullptr));
        btn_runTestImg->setText(QCoreApplication::translate("MainWindow", "\346\211\247\350\241\214", nullptr));
        groupBox_Info->setTitle(QCoreApplication::translate("MainWindow", "\346\266\210\346\201\257\346\230\276\347\244\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
