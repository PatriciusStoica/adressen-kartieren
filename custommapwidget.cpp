#include "custommapwidget.h"
#include <QKeyEvent>
#include <QStyleHints>
#include <QThreadPool>

void CustomMapWidget::initializeGL() {
    QMapLibre::GLWidget::initializeGL();
    auto* m = map();
    Q_ASSERT(m);
    m->setStyleUrl("https://tiles.openfreemap.org/styles/bright");
    m->setCoordinate({48.137, 11.575});
    m->setZoom(2.0);
}

void CustomMapWidget::mousePressEvent(QMouseEvent* ev){

    // middle
    if(ev->button() == Qt::MiddleButton){
        map()->setBearing(0.0);
    }
    else if (ev->button() == Qt::LeftButton) {
        pressPx_   = ev->position();
        dragging_  = false;
    }

    QMapLibre::GLWidget::mousePressEvent(ev);
}

void CustomMapWidget::mouseMoveEvent(QMouseEvent* ev) {
    if (ev->buttons() & Qt::LeftButton) {
        if (!dragging_) {
            const qreal moved = QLineF(pressPx_, ev->position()).length();
            if (moved > 0)
                dragging_ = true;
        }
    }

    QMapLibre::GLWidget::mouseMoveEvent(ev);
}

void CustomMapWidget::mouseReleaseEvent(QMouseEvent* ev) {
    if(dragging_)
        // if user was dragging, it now has stopped (this is the RELEASE event)
        dragging_ = false;
    else {
        // if use was not dragging, a map-pin will be placed
        if(ev->button() & Qt::LeftButton )
        addMapPin(map()->coordinateForPixel(ev->position()));
    }
    QMapLibre::GLWidget::mouseReleaseEvent(ev);
}


void CustomMapWidget::addMapPin(const QMapLibre::Coordinate& coord){
    if(QMapLibre::Map* m = map()){

        // load icon only once (less reading from file)
        if (!pinIconAdded) {
            QImage pinImg("../../img/pin.png");
            if (!pinImg.isNull()) {
                m->addAnnotationIcon("pin", pinImg);
                pinIconAdded = true;
            }
        }

        QMapLibre::SymbolAnnotation sym;
        sym.geometry = coord;                   // lat, lon (QPair<double,double>)
        sym.icon = "pin";
        QVariant ann = QVariant::fromValue(sym);

        // remove the most recent map-pin
        if (!markerIds.isEmpty()) {
            m->removeAnnotation(markerIds.takeLast());
            qDebug() << "removed at:" << coord.first << "," << coord.second;
        }
        // set the new map-pin
        QMapLibre::AnnotationID id = m->addAnnotation(ann);
        markerIds.push_back(id);

        qDebug() << "Clicked at:" << coord.first << "," << coord.second
                 << " marker id:" << id;
    }
}

CustomMapWidget::~CustomMapWidget(){
    qDebug() << "~CustomMapWidget";
    if (QMapLibre::Map* m = map()) {
        // stop any network activity and clears cached tiles
        m->setStyleJson(R"({"version":8,"sources":{},"layers":[]})");
        m->setBearing(0.0);
        m->setPitch(0.0);

        // Remove annotations
        for (auto id : markerIds)
            m->removeAnnotation(id);
        markerIds.clear();

        qDebug() << "deleting map";
        // if(m)
            // delete m;
        qDebug() << "not (ok) deleted map";
    }

    qDebug() << "Active threads in global QThreadPool:"
             << QThreadPool::globalInstance()->activeThreadCount();
    dumpObjectTree();
}


