#ifndef CHECKOUT_H
#define CHECKOUT_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QSplashScreen>
#include <QTimer>
namespace Ui {
class Checkout;
}

class Checkout : public QWidget
{
    Q_OBJECT

public:
    explicit Checkout(QWidget *parent = 0);
    ~Checkout();
    void appendRow(const QString &code, const QString &name, const QString &price);
public slots:
    void onCoderScan();
    void onYoloScan();
    void onStopScan();
    void onQuitCheckout();
    void showSplashAndAutoQuit();
    void onScannerCode(const QString &code);
signals:
    void close_and_open();
    void SendCommand(const QString &Command);
private:
    Ui::Checkout *ui;
    double calculateTotalAmount() const;
    void   updateTotalLabel();
};

#endif // CHECKOUT_H
