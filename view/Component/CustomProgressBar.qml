import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    width: 300
    height: 20

    signal seekRequested(int position)

    Rectangle {
        id: track
        anchors.fill: parent
        radius: height / 2
        color: "#e0e0e0"
    }

    Rectangle {
        id: progress
        width: (mediaController.duration > 0) ? (mediaController.position / mediaController.duration) * root.width : 0
        height: parent.height
        color: "#2196f3"
        radius: height / 2
    }

    MouseArea {
        anchors.fill: parent
        onPressed: (mouse) => {
            const newPos = (mouse.x / width) * mediaController.duration
            mediaController.position = newPos
        }
        onPositionChanged: (mouse) => {
            if (mouse.pressedButtons !== 0) {
                const newPos = (mouse.x / width) * mediaController.duration
                mediaController.position = newPos
            }
        }
    }
}
