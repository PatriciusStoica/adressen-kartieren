#ifndef CUSTOMMAPWIDGET_H
#define CUSTOMMAPWIDGET_H

#include <QMapLibreWidgets/GLWidget>

class CustomMapWidget : public QMapLibre::GLWidget {
    Q_OBJECT
public:
    using QMapLibre::GLWidget::GLWidget;
protected:
    void initializeGL() override;
};

#endif // CUSTOMMAPWIDGET_H
