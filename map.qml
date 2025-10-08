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
        // plugin: Plugin {
                    // name: "maptiler"
                    // PluginParameter { name: "maptiler.access.token"; value: "https://api.maptiler.com/maps/{style}/{z}/{x}/{y}.png?key=jwnqBG1rKhdAMKifp8UX" }
        // }
        plugin: Plugin {
                name: "mapbox"
                PluginParameter { name: "mapbox.access.token"; value: "https://api.maptiler.com/maps/{style}/{z}/{x}/{y}.png?key=jwnqBG1rKhdAMKifp8UX" }
            }
        // center: QtPositioning.coordinate(44.902775, 21.424550) // Бела Црква
        center: QtPositioning.coordinate(48.772852, 12.873319)
        zoomLevel:16

        MapQuickItem {
            anchorPoint.x: 12
            anchorPoint.y: 12
            coordinate: QtPositioning.coordinate(37.7749, -122.4194) // San Francisco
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
