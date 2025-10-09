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
#include <QStandardPaths>
#include "custommapwidget.h"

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

    QMapLibre::Settings mapSettings;
    mapSettings.setCacheDatabasePath("../maplibre-cache.db");

    mapWidget = new CustomMapWidget(mapSettings);
    //mapWidget = new QMapLibre::GLWidget(mapSettings);


    mapWidget->show();

    ui->stackedWidget->addWidget(mapWidget);
    ui->stackedWidget->setCurrentWidget(mapWidget);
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
