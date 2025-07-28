import QtQuick
import "view"
Window {
    id: root
    width: 1920
    height: 1080
    visible: true
    title: qsTr("Hello World")
    Rectangle
    {
        id: rect_Background
        anchors.fill: parent
        color: "#17161b"
        Rectangle {
            id: rect_CarInfo
            x: 22
            y: 100
            width: root.width/3.2
            height: 800
            color: "#35363f"
            radius: 50

            HomeScreen {
                radius: 50
                anchors.fill: parent
            }
        }

        Rectangle {
            id: rect_Media
            x: 660
            y: 600
            width: root.width/3.2
            height: 300
            color: "#35363f"
            radius: 50
            clip: true

            MediaScreen {
                radius: 50
                anchors.fill: parent
            }
        }

        Rectangle {
            id: rect_Weather
            x: 1293
            y: 600
            width: root.width/3.2
            height: 300
            color: "#35363f"
            radius: 50
        }

        Rectangle {
            id: rect_Navigate
            x: 660
            y: 100
            width: 1233
            height: 467
            color: "#35363f"
            radius: 50
        }

    }


}
