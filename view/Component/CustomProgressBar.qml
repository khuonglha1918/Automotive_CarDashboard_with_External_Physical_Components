// MusicProgressBar.qml
import QtQuick 2.15
import QtQuick.Controls 2.15

ProgressBar {
    id: progressBar


    height: 10
    width: 200  // Optional, unless anchored outside

    background: Rectangle {
        radius: height / 2
        color: "#555"
        border.color: "#333"
    }

    contentItem: Rectangle {
        radius: height / 2
        color: "#458156"
        width: progressBar.visualPosition * progressBar.width
        height: progressBar.height
    }
}
