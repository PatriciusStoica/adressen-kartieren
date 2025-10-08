#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "loginView.h"
#include <QDir>
#include <QPushButton>
#include <QQmlProperty>
#include <QGeoCoordinate>

#include <QMapLibreWidgets/GLWidget>
#include <QMapLibre/Settings>
#include <QMapLibre/Map>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setCentralWidget(ui->stackedWidget);

    lv = new LoginView(this);
    // lambda to delegate MainWindow::switchViews
    lv->addOnKeyPressed([this](){switchViews();});
    ui->stackedWidget->addWidget(lv);

    QMapLibre::Settings mapSettings = QMapLibre::Settings(QMapLibre::Settings::MapTilerProvider);
    mapSettings.setApiKey("jwnqBG1rKhdAMKifp8UX");
    mapSettings.setApiBaseUrl("https://api.maptiler.com");
    mapWidget = new QMapLibre::GLWidget(mapSettings);

    mapWidget->show();

    ui->stackedWidget->addWidget(mapWidget);
    ui->stackedWidget->setCurrentWidget(lv);
    qDebug()<<"endof MainWindow::constr";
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
