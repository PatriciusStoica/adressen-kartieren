#include "custommapwidget.h"

void CustomMapWidget::initializeGL() {
    QMapLibre::GLWidget::initializeGL();
    auto* m = map();
    Q_ASSERT(m);
    m->setStyleUrl("https://tiles.openfreemap.org/styles/liberty");
    m->setCoordinate({48.137, 11.575});
    m->setZoom(2.0);
}
