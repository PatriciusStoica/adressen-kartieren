#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <QWidget>
#include <functional>

// make it a "qt-ui-class" so we can access ui elements without putting everything into the header
QT_BEGIN_NAMESPACE
namespace Ui {
class LoginView;
}
QT_END_NAMESPACE

class LoginView : public QWidget {
    Q_OBJECT

public:
    LoginView(QWidget *parent = nullptr);
    ~LoginView();

    void keyPressEvent(QKeyEvent *event);
    std::vector<std::function<void()>> onKeyPressedQueue;
    void addOnKeyPressed(std::function<void()>);

private:
    Ui::LoginView *ui;

};

#endif // LOGINVIEW_H
