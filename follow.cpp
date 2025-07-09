#include "follow.h"
#include "ui_follow.h"
#include <QMovie>
Follow::Follow(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Follow),
    winking(new QMovie(":/gif/winking.gif",QByteArray(),this)),
    poke(new QMovie(":/gif/poke.gif",QByteArray(),this))
{
    ui->setupUi(this);

    ui->gifLabel->setMovie(winking);

    poke->start();
    poke->stop();
    pokeFrameTotal = poke->frameCount();

    ui->gifLabel->setAttribute(Qt::WA_AcceptTouchEvents);              // 接收触摸事件
    ui->gifLabel->installEventFilter(this);                           // 安装事件过滤器
    winking->start();

    connect(ui->QuitFollow,&QPushButton::clicked,this,&Follow::onQuitFollow);
    connect(poke, &QMovie::frameChanged,this, &Follow::onPokeFrameChanged);
}

Follow::~Follow()
{
    delete ui;
}


void Follow::onQuitFollow()
{
    emit close_and_open();
    emit QuitFollow(0,0);
    this->hide();
}

void Follow::onPokeFrameChanged(int frame)
{
    if (!inPokeCycle) return;                  // 只有在 poke 播放阶段才处理
    if (frame == pokeFrameTotal - 1) {
        // poke 播完，切回 winking
        ui->gifLabel->setMovie(winking);
        winking->start();
        inPokeCycle = false;                   // 重置状态，下次还能再戳
    }
}



bool Follow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->gifLabel &&
        (event->type() == QEvent::TouchBegin ||
         event->type() == QEvent::MouseButtonPress))
    {
        // 停掉当前动画
        ui->gifLabel->movie()->stop();

        // 只有从 winking 切到 poke，才启动一次完整的 poke 循环
        if (!inPokeCycle && ui->gifLabel->movie() == winking) {
            inPokeCycle = true;
            ui->gifLabel->setMovie(poke);
            poke->start();
        }
        return true;
    }
    return QWidget::eventFilter(watched, event);
}