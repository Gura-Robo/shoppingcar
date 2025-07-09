/********************************************************************************
** Form generated from reading UI file 'follow.ui'
**
** Created by: Qt User Interface Compiler version 5.9.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FOLLOW_H
#define UI_FOLLOW_H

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

class Ui_Follow
{
public:
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout;
    QPushButton *QuitFollow;
    QLabel *gifLabel;

    void setupUi(QWidget *Follow)
    {
        if (Follow->objectName().isEmpty())
            Follow->setObjectName(QStringLiteral("Follow"));
        Follow->resize(806, 509);
        Follow->setLayoutDirection(Qt::LeftToRight);
        gridLayout = new QGridLayout(Follow);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 3, -1);
        QuitFollow = new QPushButton(Follow);
        QuitFollow->setObjectName(QStringLiteral("QuitFollow"));
        QuitFollow->setMaximumSize(QSize(91, 20));
        QuitFollow->setMouseTracking(false);
        QuitFollow->setLayoutDirection(Qt::RightToLeft);

        verticalLayout->addWidget(QuitFollow);

        gifLabel = new QLabel(Follow);
        gifLabel->setObjectName(QStringLiteral("gifLabel"));
        gifLabel->setMinimumSize(QSize(19, 219));
        gifLabel->setMaximumSize(QSize(1342, 16777215));
        gifLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(gifLabel);


        gridLayout->addLayout(verticalLayout, 0, 0, 1, 1);


        retranslateUi(Follow);

        QMetaObject::connectSlotsByName(Follow);
    } // setupUi

    void retranslateUi(QWidget *Follow)
    {
        Follow->setWindowTitle(QApplication::translate("Follow", "Form", Q_NULLPTR));
        QuitFollow->setText(QApplication::translate("Follow", " \351\200\200\345\207\272\350\267\237\351\232\217", Q_NULLPTR));
        gifLabel->setText(QApplication::translate("Follow", "TextLabel", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class Follow: public Ui_Follow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FOLLOW_H
