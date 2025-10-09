#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "loginView.h"

#include <QMainWindow>
#include <QQuickWidget>

#include <QMapLibreWidgets/GLWidget>
#include "custommapwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    LoginView *lv;
    CustomMapWidget *mapWidget;
    // QMapLibre::GLWidget *mapWidget;
    // QQuickWidget *mapWidget;

    void switchViews();

private:
    Ui::MainWindow *ui;
    class QPushButton *b;
};
#endif // MAINWINDOW_H
