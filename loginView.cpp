#include "loginView.h"
#include "ui_loginView.h"

#include <QKeyEvent>

LoginView::LoginView(QWidget *parent)
    :QWidget(parent)
    ,ui(new Ui::LoginView){
    ui->setupUi(this);
    ui->lineEdit_2->setEchoMode(QLineEdit::Password);

    qDebug()<<"endof login_constr";
}
LoginView::~LoginView(){
    delete ui;
}

void LoginView::keyPressEvent(QKeyEvent *event){
    if(event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter){
        if(ui->lineEdit->text() == "hans" && ui->lineEdit_2->text() == "egon34")
            for(const std::function<void()> func : onKeyPressedQueue)
                func();
    }
}

void LoginView::addOnKeyPressed(std::function<void()> func){
    onKeyPressedQueue.push_back(func);
}
