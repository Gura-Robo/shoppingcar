#include "checkout.h"
#include "ui_checkout.h"

Checkout::Checkout(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Checkout)
{
    ui->setupUi(this);
    connect(ui->CoderScan,&QPushButton::clicked,this,&Checkout::onCoderScan);
    connect(ui->YoloScan,&QPushButton::clicked,this,&Checkout::onYoloScan);
    connect(ui->StopScan,&QPushButton::clicked,this,&Checkout::onStopScan);
    connect(ui->QuitCheckout,&QPushButton::clicked,this,&Checkout::onQuitCheckout);
    connect(ui->StartPay,&QPushButton::clicked,this,&Checkout::showSplashAndAutoQuit);
    // ——— 初始化 tableWidget ———
    // 假设我们要 3 列：条码/名称/价格
    ui->tableWidget->setColumnCount(3);
    ui->tableWidget->setHorizontalHeaderLabels(
        QStringList() << "条码" << "名称" << "价格"
    );
    // 最后一列拉伸填充
    ui->tableWidget->horizontalHeader()
         ->setSectionResizeMode(QHeaderView::Stretch);
}

Checkout::~Checkout()
{
    delete ui;
}


void Checkout::onCoderScan()
{
    emit SendCommand("StartCoderScan");
}

void Checkout::onYoloScan()
{
    emit SendCommand("StartYoloScan");
}

void Checkout::onStopScan()
{
    emit SendCommand("StopScan");
}

void Checkout::onScannerCode(const QString &code)
{
    if (code == "Cola")
    {    
        QString name = "百事可乐罐装330ml";
        QString price = "3元";
        this->appendRow(code, name, price);
    }
    else if(code == "Cleanser")
    {
        QString name = "丁家宜男士控油抗痘洁面乳";
        QString price = "14.3元";
        this->appendRow(code, name, price);
    }
    else if(code == "ExplosiveSalt")
    {
        QString name = "花香型爆炸盐";
        QString price = "7.39元";
        this->appendRow(code, name, price);
    }
    else if(code == "OvenRoll")
    {
        QString name = "徽味和黄山烧饼";
        QString price = "5.4元";
        this->appendRow(code, name, price);
    }
    else if(code == "RedBull")
    {
        QString name = "红牛维生素风味饮料250ml";
        QString price = "4元";
        this->appendRow(code, name, price);
    }
    else if(code == "Battery")
    {
        QString name = "小米七号彩虹电池10粒";
        QString price = "12.8元";
        this->appendRow(code, name, price);
    }
    else if(code == "Fruit")
    {
        QString name = "一袋新鲜果蔬";
        QString price = "5.3元";
        this->appendRow(code, name, price);
    }
}

void Checkout::appendRow(const QString &code,
                         const QString &name,
                         const QString &price)
{
    int row = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(row);
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(code));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(name));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(price));

    ui->tableWidget->scrollToBottom();

    updateTotalLabel();
}

double Checkout::calculateTotalAmount() const
{
    double total = 0.0;
    int rows = ui->tableWidget->rowCount();
    QRegExp rx("[^0-9\\.]+");  // 匹配非数字或小数点的字符
    for (int i = 0; i < rows; ++i) {
        QTableWidgetItem *it = ui->tableWidget->item(i, 2);
        if (!it) continue;
        QString text = it->text();
        // 去掉“元”等非数字字符
        text.remove(rx);
        bool ok = false;
        double v = text.toDouble(&ok);
        if (ok) total += v;
    }
    return total;
}

void Checkout::updateTotalLabel()
{
    double sum = calculateTotalAmount();
    ui->TotalAmount->setText(
        QString("总金额：%1 元").arg(sum, 0, 'f', 2)
    );
}

void Checkout::onQuitCheckout()
{
    emit close_and_open();
    this->hide();
}

void Checkout::showSplashAndAutoQuit()
{
    // 1）加载原始图片
    QPixmap orig(":/images/paycode.png");

    // 2）按比例缩放到合适大小，例如最大宽度 400，高度自适应
    const int maxWidth  = 800;
    const int maxHeight = 500;
    QPixmap scaled = orig.scaled(
        maxWidth, maxHeight,
        Qt::KeepAspectRatio,       // 保持长宽比
        Qt::SmoothTransformation   // 平滑缩放
    );

    // 3）用缩放后的 pixmap 创建 Splash
    auto *splash = new QSplashScreen(scaled);
    splash->setWindowFlag(Qt::WindowStaysOnTopHint);
    splash->show();

    // 4）定时 3 秒后关闭并退出
    QTimer::singleShot(6000, this, [this, splash]() {
        splash->close();
        splash->deleteLater();
        this->onQuitCheckout();
    });
}