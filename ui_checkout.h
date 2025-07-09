/********************************************************************************
** Form generated from reading UI file 'checkout.ui'
**
** Created by: Qt User Interface Compiler version 5.9.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHECKOUT_H
#define UI_CHECKOUT_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Checkout
{
public:
    QGridLayout *gridLayout_4;
    QGridLayout *gridLayout_3;
    QGridLayout *gridLayout_2;
    QLabel *label;
    QLabel *label_2;
    QGridLayout *gridLayout;
    QPushButton *StopScan;
    QPushButton *CoderScan;
    QPushButton *YoloScan;
    QPushButton *QuitCheckout;
    QTableWidget *tableWidget;
    QLabel *TotalAmount;
    QPushButton *StartPay;

    void setupUi(QWidget *Checkout)
    {
        if (Checkout->objectName().isEmpty())
            Checkout->setObjectName(QStringLiteral("Checkout"));
        Checkout->resize(472, 266);
        gridLayout_4 = new QGridLayout(Checkout);
        gridLayout_4->setObjectName(QStringLiteral("gridLayout_4"));
        gridLayout_3 = new QGridLayout();
        gridLayout_3->setObjectName(QStringLiteral("gridLayout_3"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        label = new QLabel(Checkout);
        label->setObjectName(QStringLiteral("label"));
        QFont font;
        font.setPointSize(18);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(Checkout);
        label_2->setObjectName(QStringLiteral("label_2"));
        label_2->setLayoutDirection(Qt::LeftToRight);
        label_2->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_2, 1, 0, 1, 1);


        gridLayout_3->addLayout(gridLayout_2, 0, 0, 1, 5);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        StopScan = new QPushButton(Checkout);
        StopScan->setObjectName(QStringLiteral("StopScan"));
        StopScan->setMaximumSize(QSize(16777215, 60));

        gridLayout->addWidget(StopScan, 2, 0, 1, 1);

        CoderScan = new QPushButton(Checkout);
        CoderScan->setObjectName(QStringLiteral("CoderScan"));
        CoderScan->setMaximumSize(QSize(16777215, 60));

        gridLayout->addWidget(CoderScan, 0, 0, 1, 1);

        YoloScan = new QPushButton(Checkout);
        YoloScan->setObjectName(QStringLiteral("YoloScan"));
        YoloScan->setMaximumSize(QSize(16777215, 60));

        gridLayout->addWidget(YoloScan, 1, 0, 1, 1);

        QuitCheckout = new QPushButton(Checkout);
        QuitCheckout->setObjectName(QStringLiteral("QuitCheckout"));

        gridLayout->addWidget(QuitCheckout, 4, 0, 1, 1);


        gridLayout_3->addLayout(gridLayout, 1, 0, 1, 1);

        tableWidget = new QTableWidget(Checkout);
        tableWidget->setObjectName(QStringLiteral("tableWidget"));

        gridLayout_3->addWidget(tableWidget, 1, 1, 1, 1);

        TotalAmount = new QLabel(Checkout);
        TotalAmount->setObjectName(QStringLiteral("TotalAmount"));

        gridLayout_3->addWidget(TotalAmount, 1, 2, 1, 1);

        StartPay = new QPushButton(Checkout);
        StartPay->setObjectName(QStringLiteral("StartPay"));

        gridLayout_3->addWidget(StartPay, 2, 2, 1, 1);


        gridLayout_4->addLayout(gridLayout_3, 0, 0, 1, 1);


        retranslateUi(Checkout);

        QMetaObject::connectSlotsByName(Checkout);
    } // setupUi

    void retranslateUi(QWidget *Checkout)
    {
        Checkout->setWindowTitle(QApplication::translate("Checkout", "Form", Q_NULLPTR));
        label->setText(QApplication::translate("Checkout", "\347\273\223\347\256\227\351\241\265\351\235\242", Q_NULLPTR));
        label_2->setText(QApplication::translate("Checkout", "\346\254\242\350\277\216\344\275\277\347\224\250\350\207\252\345\212\251\347\273\223\345\270\220\345\212\251\346\211\213\357\274\214\350\277\231\351\207\214\344\274\230\346\203\240\345\244\232\345\244\232\345\223\246\357\275\236\357\275\236", Q_NULLPTR));
        StopScan->setText(QApplication::translate("Checkout", "\347\273\223\346\235\237\350\257\206\345\210\253", Q_NULLPTR));
        CoderScan->setText(QApplication::translate("Checkout", "\346\211\253\347\240\201\350\257\206\345\210\253", Q_NULLPTR));
        YoloScan->setText(QApplication::translate("Checkout", "AI\350\257\206\345\210\253", Q_NULLPTR));
        QuitCheckout->setText(QApplication::translate("Checkout", "\350\277\224\345\233\236", Q_NULLPTR));
        TotalAmount->setText(QApplication::translate("Checkout", "\346\200\273\351\207\221\351\242\235: 0\345\205\203 ", Q_NULLPTR));
        StartPay->setText(QApplication::translate("Checkout", "\347\241\256\350\256\244\344\273\230\346\254\276", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class Checkout: public Ui_Checkout {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHECKOUT_H
