#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <QWidget>
#include "mainwindow.h"

namespace Ui {
class Navigation;
}

class Navigation : public QWidget
{
    Q_OBJECT

public:
    explicit Navigation(QWidget *parent = nullptr);
    ~Navigation();
signals:
    void close_and_open();
    void QuitNavigation(quint8 modeFollow, quint8 modeNav);
    void ChoosePosition(quint8 ChoosePosition);

public slots:
    void onChooseClothes();
    void onChooseLivingTool();
    void onChooseFood();
    void onQuitNavigation();
private:
    Ui::Navigation *ui;
};

#endif // NAVIGATION_H



