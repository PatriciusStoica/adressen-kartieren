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
    // ui->setupUi(this);

    lv = new LoginView(this);
    // lambda to delegate MainWindow::switchViews
    lv->addOnKeyPressed([this](){switchViews();});

    QMapLibre::Settings mapSettings;
    mapSettings.setCacheDatabasePath("../../maplibre-cache.db");
    mapWidget = new CustomMapWidget(mapSettings);
    mapWidget->setParent(this);

    setCentralWidget(mapWidget);
    qDebug()<<"endof MainWindow::constr";
}

void MainWindow::switchViews(){
    if(ui->centralwidget == lv)
        setCentralWidget(mapWidget);
    else
        setCentralWidget(lv);
}

void MainWindow::closeEvent(QCloseEvent* e){
    qApp->exit(0);
    qApp->quit();
}

MainWindow::~MainWindow()
{
    qDebug() << "~MainWindow";
    delete ui;
    lv->deleteLater();
    mapWidget->deleteLater();
}
