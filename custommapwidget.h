#ifndef CUSTOMMAPWIDGET_H
#define CUSTOMMAPWIDGET_H

#include <QVector>
#include <QMapLibreWidgets/GLWidget>

class CustomMapWidget : public QMapLibre::GLWidget {
    Q_OBJECT
public:
    using QMapLibre::GLWidget::GLWidget;
protected:
    void initializeGL() override;
private slots:
    void onMapClicked(const QMapLibre::Coordinate& c);
private:
    bool pinIconAdded = false;
    QVector<QMapLibre::AnnotationID> markerIds;
};

#endif // CUSTOMMAPWIDGET_H
