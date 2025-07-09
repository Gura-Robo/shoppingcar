/********************************************************************************
** Form generated from reading UI file 'navigation.ui'
**
** Created by: Qt User Interface Compiler version 5.9.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NAVIGATION_H
#define UI_NAVIGATION_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Navigation
{
public:
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout;
    QLabel *navigation;
    QLabel *Position;
    QGridLayout *gridLayout;
    QPushButton *LivingTool;
    QPushButton *Clothes;
    QPushButton *Food;
    QPushButton *QuitNavigation;

    void setupUi(QWidget *Navigation)
    {
        if (Navigation->objectName().isEmpty())
            Navigation->setObjectName(QStringLiteral("Navigation"));
        Navigation->resize(400, 300);
        gridLayout_2 = new QGridLayout(Navigation);
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        navigation = new QLabel(Navigation);
        navigation->setObjectName(QStringLiteral("navigation"));
        QFont font;
        font.setPointSize(29);
        navigation->setFont(font);
        navigation->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(navigation);

        Position = new QLabel(Navigation);
        Position->setObjectName(QStringLiteral("Position"));
        QFont font1;
        font1.setPointSize(14);
        Position->setFont(font1);

        verticalLayout->addWidget(Position);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        LivingTool = new QPushButton(Navigation);
        LivingTool->setObjectName(QStringLiteral("LivingTool"));
        LivingTool->setFont(font1);

        gridLayout->addWidget(LivingTool, 0, 0, 1, 1);

        Clothes = new QPushButton(Navigation);
        Clothes->setObjectName(QStringLiteral("Clothes"));
        Clothes->setFont(font1);

        gridLayout->addWidget(Clothes, 0, 3, 1, 1);

        Food = new QPushButton(Navigation);
        Food->setObjectName(QStringLiteral("Food"));
        Food->setFont(font1);

        gridLayout->addWidget(Food, 0, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        QuitNavigation = new QPushButton(Navigation);
        QuitNavigation->setObjectName(QStringLiteral("QuitNavigation"));

        verticalLayout->addWidget(QuitNavigation);


        gridLayout_2->addLayout(verticalLayout, 0, 0, 1, 1);


        retranslateUi(Navigation);

        QMetaObject::connectSlotsByName(Navigation);
    } // setupUi

    void retranslateUi(QWidget *Navigation)
    {
        Navigation->setWindowTitle(QApplication::translate("Navigation", "Form", Q_NULLPTR));
        navigation->setText(QApplication::translate("Navigation", "\345\257\274\350\210\252\346\250\241\345\274\217", Q_NULLPTR));
        Position->setText(QApplication::translate("Navigation", "\350\257\267\351\200\211\346\213\251\346\202\250\346\203\263\345\216\273\347\232\204\345\234\260\347\202\271", Q_NULLPTR));
        LivingTool->setText(QApplication::translate("Navigation", "\347\224\237\346\264\273\347\224\250\345\223\201", Q_NULLPTR));
        Clothes->setText(QApplication::translate("Navigation", "\346\234\215\350\243\205\345\214\272", Q_NULLPTR));
        Food->setText(QApplication::translate("Navigation", "\351\243\237\345\223\201\345\214\272", Q_NULLPTR));
        QuitNavigation->setText(QApplication::translate("Navigation", "\351\200\200\345\207\272\345\257\274\350\210\252\346\250\241\345\274\217", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class Navigation: public Ui_Navigation {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NAVIGATION_H
