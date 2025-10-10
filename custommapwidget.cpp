#include "custommapwidget.h"
#include <QKeyEvent>

void CustomMapWidget::initializeGL() {
    QMapLibre::GLWidget::initializeGL();
    auto* m = map();
    Q_ASSERT(m);
    m->setStyleUrl("https://tiles.openfreemap.org/styles/bright");
    m->setCoordinate({48.137, 11.575});
    m->setZoom(2.0);

    connect(this, &QMapLibre::GLWidget::onMousePressEvent,
            this, &CustomMapWidget::onMapClicked);
}

void CustomMapWidget::onMapClicked(const QMapLibre::Coordinate& coord) {
    QMapLibre::Map* m = map();
    if (!m) return;

    // add icon once (from a resource or file)
    if (!pinIconAdded) {
        // e.g., add a 32x32 PNG from your Qt resources (":/img/pin.png")
        QImage pinImg("../../img/pin.png");
        if (!pinImg.isNull()) {
            m->addAnnotationIcon("pin", pinImg);
            pinIconAdded = true;
        }
    }

    QMapLibre::SymbolAnnotation sym;
    sym.geometry = coord;    // lat, lon (QPair<double,double>)
    sym.icon = "pin";    // the icon name we added above
    QVariant ann = QVariant::fromValue(sym);

    // add it and keep the id if you want to update/remove later
    if (!markerIds.isEmpty()) {
        m->removeAnnotation(markerIds.takeLast());
        qDebug() << "removed at:" << coord.first << "," << coord.second;
    }
    QMapLibre::AnnotationID id = m->addAnnotation(ann);
    markerIds.push_back(id);

    qDebug() << "Clicked at:" << coord.first << "," << coord.second
             << " marker id:" << id;



}

