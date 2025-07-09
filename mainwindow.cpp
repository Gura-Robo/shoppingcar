#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QDebug>
#include "checkout.h"
#include "navigation.h"
#include "follow.h"


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow), 
    SerialMgr(new SerialManager(this)) 
{   
    ui->setupUi(this);

    // 连接串口管理器的信号
    connect(SerialMgr, &SerialManager::errorOccurred,
            this, [](const QString &err){
                qWarning() << "串口错误：" << err;
            });

    connect(ui->Follow, &QPushButton::clicked, this, &MainWindow::onFollowMode);
    connect(ui->Navigation, &QPushButton::clicked, this, &MainWindow::onNavigationMode);
    connect(this,&MainWindow::chooseMode,SerialMgr,&SerialManager::onSendModeFrame);
    connect(ui->QuitShopping,&QPushButton::clicked,this,&MainWindow::onQuitShopping);


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onOpenAndClose()
{
    this->showMaximized();
}

void MainWindow::onFollowMode()
{
    // 如果指针为空（尚未创建或已被删除），才 new
    if (followWindow.isNull()) {
        followWindow = new Follow;
        connect(followWindow, &Follow::close_and_open,
                this, &MainWindow::onOpenAndClose);
        connect(followWindow, &Follow::QuitFollow,
                SerialMgr,   &SerialManager::onSendModeFrame);
        // 关闭窗口时自动 delete，QPointer 会置空
        followWindow->setAttribute(Qt::WA_DeleteOnClose);
    }
    // 已经有实例，直接显示／激活
    emit chooseMode(1,0);
    followWindow->showMaximized();
    followWindow->raise();
    followWindow->activateWindow();
    this->hide();
}

void MainWindow::onNavigationMode()
{
    if (navigationWindow.isNull()) {
        navigationWindow = new Navigation;
        connect(navigationWindow, &Navigation::close_and_open,
                this, &MainWindow::onOpenAndClose);
        connect(navigationWindow, &Navigation::QuitNavigation,
                SerialMgr,   &SerialManager::onSendModeFrame);
        connect(navigationWindow, &Navigation::ChoosePosition,
                SerialMgr,   &SerialManager::onSendPositionFrame);
        navigationWindow->setAttribute(Qt::WA_DeleteOnClose);
    }
    emit chooseMode(0,1);
    navigationWindow->showMaximized();
    navigationWindow->raise();
    navigationWindow->activateWindow();
    this->hide();
}

void MainWindow::onQuitShopping()
{
    if (checkoutWindow.isNull()) {
        checkoutWindow = new Checkout;
        connect(checkoutWindow, &Checkout::SendCommand,
                SerialMgr,    &SerialManager::onSendCommandFrame);
        connect(SerialMgr,   &SerialManager::dataReceived,
                checkoutWindow, &Checkout::onScannerCode);
        connect(checkoutWindow, &Checkout::close_and_open,
                this,            &MainWindow::onOpenAndClose);
        checkoutWindow->setAttribute(Qt::WA_DeleteOnClose);
    }
    checkoutWindow->showMaximized();
    checkoutWindow->raise();
    checkoutWindow->activateWindow();
    this->hide();
}