#include "navigation.h"
#include "ui_navigation.h"

Navigation::Navigation(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Navigation)
{
    ui->setupUi(this);

    connect(ui->LivingTool, &QPushButton::clicked, this, &Navigation::onChooseLivingTool);
    connect(ui->Food, &QPushButton::clicked, this, &Navigation::onChooseFood);
    connect(ui->Clothes, &QPushButton::clicked, this, &Navigation::onChooseClothes);
    connect(ui->QuitNavigation, &QPushButton::clicked, this, &Navigation::onQuitNavigation);
}

Navigation::~Navigation()
{
    delete ui;
}

void Navigation::onQuitNavigation()
{
    emit close_and_open();
    emit QuitNavigation(0,0);
    emit ChoosePosition(0);
    this->hide();
}

void Navigation::onChooseLivingTool()
{
    emit ChoosePosition(1);
}

void Navigation::onChooseFood()
{
    emit ChoosePosition(2);
}

void Navigation::onChooseClothes()
{
    emit ChoosePosition(3);
}