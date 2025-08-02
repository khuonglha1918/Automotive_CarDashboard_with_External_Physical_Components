import QtQuick 2.15
import QtQuick.Controls
import "Component"

Item {
    id: root
    width: parent.width
    height: parent.height
    property real spacing: root.height/20
    property string musicname: "Music Name here!!"
    property string artistname: "Artist Name here!!"
    property int radius: 50

    Rectangle {
        id: rect_Background
        anchors.fill: parent
        color: "#35363f"
        radius: root.radius
    }

    Rectangle {
        id: rect_MusicPicute
        height: parent.height/2.5
        width: height
        radius: width/6

        anchors {
            top: parent.top
            topMargin: root.spacing*2
            left: parent.left
            leftMargin: root.spacing*2
        }

    }

    Text {
            id: txt_MusicName
            color: "#458156"
            text: musicname
            font.pixelSize: root.spacing/0.86 // ~23
            elide: Text.ElideRight

            anchors {
                top: rect_MusicPicute.top
                topMargin: root.height * 0.04
                left: rect_MusicPicute.right
                leftMargin: root.spacing
                right: parent.right
                rightMargin: root.spacing
            }

            verticalAlignment: Text.AlignVCenter
            wrapMode: Text.Wrap
        }

    Text {
            id: txt_ArtistName
            color: "#ffffff"
            text: artistname
            font.pixelSize: root.spacing
            elide: Text.ElideRight

            anchors {
                top: txt_MusicName.bottom
                topMargin: root.spacing/1.5
                left: rect_MusicPicute.right
                leftMargin: root.spacing
                right: parent.right
                rightMargin: root.spacing
            }

            verticalAlignment: Text.AlignVCenter
            wrapMode: Text.Wrap
        }

    CustomProgressBar {
        id: progressBar
        from: 0
        to: 1
        value: 0.5
        anchors {
            bottom: rect_MusicPicute.bottom
            bottomMargin: root.spacing/2
            left: rect_MusicPicute.right
            leftMargin: root.spacing*3
            right: root.right
            rightMargin: root.spacing*4
        }
        height: root.spacing/3
    }

    Text {
        id: txt_MusicProgress
        text: qsTr("1:30")
        color: "#FFFFFF"
        anchors{
            left: rect_MusicPicute.right
            leftMargin: spacing
            bottom: progressBar.bottom
        }
    }

    Text {
        id: txt_MusicTotalTime
        text: qsTr("5:30")
        color: "#FFFFFF"
        anchors{
            left: progressBar.right
            leftMargin: spacing
            bottom: progressBar.bottom
        }
    }

    Rectangle {
        id: rect_ShuffleButton
        height: root.height/7
        width: height
        color: "transparent"
        anchors {
            bottom: root.bottom
            left: root.left
            bottomMargin: root.spacing*4
            leftMargin: root.spacing*4
        }
        Image {
            id: img_ShuffleButton
            anchors.fill: parent
            source: "qrc:/resource/shuffle.png"
        }
    }

    Rectangle {
        id: rect_PreviousButton
        height: root.height/7
        width: height
        color: "transparent"
        anchors {
            bottom: root.bottom
            left: root.left
            bottomMargin: root.spacing*4
            leftMargin: root.spacing*8 + width
        }
        Image {
            id: img_PreviousButton
            anchors.fill: parent
            source: "qrc:/resource/previous.png"
        }
    }

    Rectangle {
        id: rect_PausePlayButton
        height: root.height/7
        width: height
        color: "transparent"
        anchors {
            bottom: root.bottom
            left: root.left
            bottomMargin: root.spacing*4
            leftMargin: root.spacing*12 + width*2
        }
        Image {
            id: img_PausePlayButton
            anchors.fill: parent
            source: "qrc:/resource/pause.png"
        }
    }

    Rectangle {
        id: rect_nextButton
        height: root.height/7
        width: height
        color: "transparent"
        anchors {
            bottom: root.bottom
            left: root.left
            bottomMargin: root.spacing*4
            leftMargin: root.spacing*16 + width*3
        }
        Image {
            id: img_nextButton
            anchors.fill: parent
            source: "qrc:/resource/previous.png"
        }
        rotation: 180
    }

    Rectangle {
        id: rect_RepeatButton
        height: root.height/7
        width: height
        color: "transparent"
        anchors {
            bottom: root.bottom
            left: root.left
            bottomMargin: root.spacing*4
            leftMargin: root.spacing*20 + width*4
        }
        Image {
            id: img_RepeatButton
            anchors.fill: parent
            source: "qrc:/resource/repeat.png"
        }
    }
}
