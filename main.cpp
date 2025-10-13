#include "mainwindow.h"

#include <QApplication>
#include <QThreadPool>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon("../../img/pin.png"));
    MainWindow w;

    w.show();

    return a.exec();
}
