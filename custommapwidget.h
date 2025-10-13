#ifndef CUSTOMMAPWIDGET_H
#define CUSTOMMAPWIDGET_H

#include <QVector>
#include <QMapLibreWidgets/GLWidget>

class CustomMapWidget : public QMapLibre::GLWidget {
    Q_OBJECT
public:
    using QMapLibre::GLWidget::GLWidget;
    ~CustomMapWidget();
protected:
    void initializeGL() override;
private slots:
    void addMapPin(const QMapLibre::Coordinate& coord);

    // capturing mouseEvents to differ between simple *click* and ->drag->
    void mousePressEvent (QMouseEvent* ev) override;
    void mouseMoveEvent(QMouseEvent* ev) override;
    void mouseReleaseEvent(QMouseEvent* ev) override;
private:
    bool pinIconAdded = false;
    QVector<QMapLibre::AnnotationID> markerIds;

    // for dragging
    QPointF pressPx_;           // recently read pixel clicked by mouseEvent (for comparison if dragging)
    bool    dragging_ = false;
};
#endif // CUSTOMMAPWIDGET_H
