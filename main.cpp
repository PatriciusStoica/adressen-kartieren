#include "mainwindow.h"

#include <QApplication>
#include <QThreadPool>
#include <QIcon>

int main(int argc, char *argv[])
{
    qputenv("QML_DISABLE_PROFILER", "1");
    qputenv("QML_DISABLE_REMOTE_DEBUG", "1");
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon("../../img/pin.png"));
    MainWindow w;

    w.show();

    return a.exec();
}
