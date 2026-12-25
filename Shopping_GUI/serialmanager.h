// serialmanager.h
#ifndef SERIALMANAGER_H
#define SERIALMANAGER_H

#include <QObject>
#include <QSerialPort>
#include <QByteArray>
#include <QDebug>
class SerialManager : public QObject
{
    Q_OBJECT
public:
    explicit SerialManager(QObject *parent = nullptr);
    ~SerialManager();

    // 发送数据
    bool sendData(const QByteArray &data);


signals:
    void dataReceived(const QString &str);
    void errorOccurred(const QString &errString);

public slots:
    void onReadyRead();
    bool onSendModeFrame(quint8 modeFollow, quint8 modeNav);
    bool onSendPositionFrame(quint8 ChoosePosition);
    bool onSendCommandFrame(const QString &text); 
private:
    QSerialPort *m_serial;
    QByteArray   m_rxbuffer;
    QByteArray   m_txbuffer{QByteArray("\xAA\x00\x00\x00\x00\x00\x0D\x0A", 8)};
};

#endif // SERIALMANAGER_H

