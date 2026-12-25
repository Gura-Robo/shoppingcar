#ifndef FOLLOW_H
#define FOLLOW_H

#include <QWidget>
#include <QMovie>
#include <QLabel>
namespace Ui {
class Follow;
}

class Follow : public QWidget
{
    Q_OBJECT

public:
    explicit Follow(QWidget *parent = 0);
    ~Follow();
protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
signals:
    void close_and_open();
    void QuitFollow(quint8 modeFollow, quint8 modeNav);
private slots:
    void onQuitFollow();
    void onPokeFrameChanged(int frame);
private:
    Ui::Follow *ui;
    QMovie * winking;
    QMovie * poke ;
    int pokeFrameTotal = 0;    // 用来存 poke 的总帧数
    bool inPokeCycle = false; // 当前是否正在播放 poke
};

#endif // FOLLOW_H
