import QtQuick 2.15
import QtQuick.Controls 2.15
import QtPositioning 5.15
import QtLocation 5.15

Rectangle {
    width: 800
    height: 600

    Map{
        id: map
        anchors.fill: parent
        plugin: Plugin {
            name:"osm"
        }
        center: QtPositioning.coordinate(44.902775, 21.424550)
        zoomLevel:20

        MapQuickItem {
            anchorPoint.x: 12
            anchorPoint.y: 12
            coordinate: QtPositioning.coordinate(37.7749, -122.4194)
            sourceItem: Rectangle {
                width: 24
                height: 24
                color: "red"
                border.color: "black"
                radius: 12
            }
        }
    }
}
