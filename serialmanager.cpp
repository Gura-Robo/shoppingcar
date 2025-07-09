// serialmanager.cpp
#include "serialmanager.h"
SerialManager::SerialManager(QObject *parent)
  : QObject(parent)
  , m_serial(new QSerialPort(this))
  , m_rxbuffer()
  , m_txbuffer("\xAA\x00\x00\x00\x00\x00\x0D\x0A", 8)
{
    // 串口基本配置
    m_serial->setPortName("/dev/ttyTHS1");
    m_serial->setBaudRate(QSerialPort::Baud115200);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    // 尝试打开端口
    if (!m_serial->open(QIODevice::ReadWrite)) {
        qWarning() << "[SerialManager] 打开串口失败：" << m_serial->errorString();
        emit errorOccurred(m_serial->errorString());
        return;
    }
    qDebug() << "[SerialManager] 串口已打开：" << m_serial->portName();

    // 信号槽连接
    connect(m_serial, &QSerialPort::readyRead,
            this,      &SerialManager::onReadyRead);
    connect(m_serial, &QSerialPort::errorOccurred,
            this, [this](QSerialPort::SerialPortError err){
                if (err != QSerialPort::NoError) {
                    qWarning() << "[SerialManager] 串口错误：" << m_serial->errorString();
                    emit errorOccurred(m_serial->errorString());
                }
            });

}

SerialManager::~SerialManager()
{
    if (m_serial->isOpen()) {
        m_serial->close();
        qDebug() << "[SerialManager] 串口已关闭";
    }
}

bool SerialManager::onSendModeFrame(quint8 modeFollow, quint8 modeNav)
{
    if (!m_serial->isOpen()) 
    {
        qWarning() << "[SerialManager] 发送失败：串口未打开";
        return false;
    }
    // 填充模板
    m_txbuffer[1] = static_cast<char>(modeFollow);
    m_txbuffer[2] = static_cast<char>(modeNav);
    qDebug() << "[SerialManager] 准备发送模式帧，Follow="
             << modeFollow << ", Navigation=" << modeNav;
    qDebug() << "[SerialManager] 模板内容：" << m_txbuffer.toHex(' ').toUpper();
    return sendData(m_txbuffer);
}

bool SerialManager::onSendPositionFrame(quint8 ChoosePosition)
{
    if (!m_serial->isOpen()) 
    {
        qWarning() << "[SerialManager] 发送失败：串口未打开";
        return false;
    }
    // 填充模板
    m_txbuffer[3] = static_cast<char>(ChoosePosition);
    qDebug() << "[SerialManager] 准备发送模式帧，Follow="
             << ChoosePosition;
    qDebug() << "[SerialManager] 模板内容：" << m_txbuffer.toHex(' ').toUpper();
    return sendData(m_txbuffer);
}
bool SerialManager::sendData(const QByteArray &data)
{
    if (!m_serial->isOpen()) {
        qWarning() << "[SerialManager] 发送失败：串口未打开";
        return false;
    }

    qDebug() << "[SerialManager] 写入数据：" << data.toHex(' ').toUpper();
    qint64 written = m_serial->write(data);
    qDebug() << "[SerialManager] 实际写入字节：" << written << "/"
             << data.size();
    if (written != data.size()) {
        qWarning() << "[SerialManager] 写入不完整";
        return false;
    }
    return true;
}

void SerialManager::onReadyRead()
{
    QByteArray chunk = m_serial->readAll();
    m_rxbuffer.append(chunk);

    int idx;
    while ((idx = m_rxbuffer.indexOf('\n')) != -1) 
    {
        QByteArray frame = m_rxbuffer.left(idx + 1);
        m_rxbuffer.remove(0, idx + 1);

        QString text = QString::fromUtf8(frame).trimmed();

        emit dataReceived(text);
    }
}
bool SerialManager::onSendCommandFrame(const QString &text)
{
    // 1. 检查串口状态
    if (!m_serial->isOpen()) {
        qWarning() << "[SerialManager] 发送命令失败：串口未打开";
        emit errorOccurred("Serial port not open");
        return false;
    }

    // 2. 构建命令帧：UTF-8 编码 + 行结束符
    QByteArray cmd = text.toUtf8();
    if (!cmd.endsWith("\n")) {
        cmd.append("\n");
    }

    // 3. 日志输出
    qDebug() << "[SerialManager] 准备发送命令帧：" << text;
    qDebug() << "[SerialManager] 命令帧内容(hex):" << cmd.toHex(' ').toUpper();

    // 4. 发送
    if (!sendData(cmd)) {
        qWarning() << "[SerialManager] 命令发送失败";
        emit errorOccurred("Failed to send command");
    }
    return true;
}
