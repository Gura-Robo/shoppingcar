#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "serialmanager.h"
#include <QPointer>

class Follow;
class Navigation;
class Checkout;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void chooseMode(quint8 modeFollow, quint8 modeNav);
private slots:
    void onFollowMode();
    void onNavigationMode();
    void onOpenAndClose();
    void onQuitShopping();
private:
    Ui::MainWindow *ui;
    SerialManager* SerialMgr;
    QPointer<Follow> followWindow;
    QPointer<Navigation> navigationWindow;
    QPointer<Checkout> checkoutWindow;
};

#endif // MAINWINDOW_H

