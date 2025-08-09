import QtQuick
import QtMultimedia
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
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.leftMargin: parent.width * 0.011 // ~22/1920
            anchors.topMargin: parent.height * 0.093 // ~100/1080
            width: parent.width / 3.2
            height: parent.height * 0.74           // ~800/1080
            color: "#35363f"
            radius: 50

            HomeScreen {
                anchors.fill: parent
            }
        }

        Rectangle {
            id: rect_Media
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.leftMargin: parent.width * 0.344 // ~660/1920
            anchors.topMargin: parent.height * 0.556 // ~600/1080
            width: parent.width / 3.2
            height: parent.height * 0.278            // ~300/1080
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
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.leftMargin: parent.width * 0.673 // ~1293/1920
            anchors.topMargin: parent.height * 0.556 // ~600/1080
            width: parent.width / 3.2
            height: parent.height * 0.278            // ~300/1080
            color: "#35363f"
            radius: 50
        }

        Rectangle {
            id: rect_Navigate
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.leftMargin: parent.width * 0.344 // ~660/1920
            anchors.topMargin: parent.height * 0.093 // ~100/1080
            width: parent.width * 0.642              // ~1233/1920
            height: parent.height * 0.433            // ~467/1080
            color: "#35363f"
            radius: 50
        }

    }


}
