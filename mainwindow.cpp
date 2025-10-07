#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "loginView.h"
#include <QDir>
#include <QPushButton>
#include <QQmlProperty>
#include <QGeoCoordinate>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setCentralWidget(ui->stackedWidget);

    lv = new LoginView(this);
    // lv->setOnKeyPressed(MainWindow::switchViews);
    lv->addOnKeyPressed([this](){
        switchViews();
    });
    ui->stackedWidget->addWidget(lv);

    mapWidget = new QQuickWidget(this);
    mapWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);
    mapWidget->setSource(QUrl::fromLocalFile("../../map.qml"));
    ui->stackedWidget->addWidget(mapWidget);



    ui->stackedWidget->setCurrentWidget(lv);
    // ui->stackedWidget->setCurrentWidget(mapWidget);


    // b = new QPushButton("Click",this);
    // setCentralWidget(b);
}

void MainWindow::switchViews(){
    if(ui->stackedWidget->currentWidget() == lv)
        ui->stackedWidget->setCurrentWidget(mapWidget);
    else
        ui->stackedWidget->setCurrentWidget(lv);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete lv;
    delete mapWidget;
}
