import QtQuick 2.15
import QtQuick.Controls
import "Component"
import Qt5Compat.GraphicalEffects
Item {
    id: root
    width: parent.width
    height: parent.height
    property real spacing: root.height/20
    property string musicname: "Music Name here!!"
    property string artistname: "Artist Name here!!"
    property int radius: 50
    property bool repeatOn: false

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
        radius: width/3
        clip: true

        anchors {
            top: parent.top
            topMargin: root.spacing*2
            left: parent.left
            leftMargin: root.spacing*2
        }

        Image {
                id: img_MusicPicture
                anchors.fill: parent
                fillMode: Image.PreserveAspectCrop
                source: mediaController.albumArt
                smooth: true
                mipmap: true

                layer.enabled: true
                layer.smooth: true
                layer.effect: OpacityMask {
                    maskSource: Rectangle {
                        width: img_MusicPicture.width
                        height: img_MusicPicture.height
                        radius: width / 4
                    }
                }
            }
    }

    Text {
            id: txt_MusicName
            color: "#458156"
            text: mediaController.currentSongName
            font.pixelSize: root.spacing*1.5 // ~23
            elide: Text.ElideRight

            anchors {
                top: rect_MusicPicute.top
                topMargin: root.height * 0.03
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
            text: mediaController.currentArtist
            font.pixelSize: root.spacing*1.5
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

    function formatTime(ms) {
        let totalSeconds = Math.floor(ms / 1000)
        let minutes = Math.floor(totalSeconds / 60)
        let seconds = totalSeconds % 60
        return minutes + ":" + (seconds < 10 ? "0" + seconds : seconds)
    }

    Text {
        id: txt_MusicProgress
        text: formatTime(mediaController.position)
        color: "#FFFFFF"
        anchors{
            right: progressBar.left
            rightMargin: spacing/2
            verticalCenter: progressBar.verticalCenter
        }
    }

    Text {
        id: txt_MusicTotalTime
        text: formatTime(mediaController.duration)
        color: "#FFFFFF"
        anchors{
            left: progressBar.right
            leftMargin: spacing/2
            verticalCenter: progressBar.verticalCenter
        }
    }

    Rectangle {
        id: rect_ShuffleButton
        height: root.height/7
        width: height
        color: "transparent"
        property bool shuffleOn: false
        anchors {
            bottom: root.bottom
            left: root.left
            bottomMargin: root.spacing*4
            leftMargin: root.spacing*4
        }
        Rectangle {
                id: highlightCircleShuffle
                anchors.centerIn: parent
                width: parent.width * 1.2
                height: width
                radius: width / 2
                color: "lightgreen"
                opacity: rect_ShuffleButton.shuffleOn ? 0.3 : 0.0
                Behavior on opacity { NumberAnimation { duration: 200 } }
            }
        Image {
            id: img_ShuffleButton
            anchors.fill: parent
            source: "qrc:/resource/shuffle.png"
            smooth: true
            mipmap: true
            antialiasing: true
        }
        MouseArea {
            anchors.fill: parent
            onClicked: {
                rect_ShuffleButton.shuffleOn = !rect_ShuffleButton.shuffleOn
                console.log("Shuffle button clicked. New state:", rect_ShuffleButton.shuffleOn)
                mediaController.shuffle()
            }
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
            source: "qrc:/resource/next.png"
            smooth: true
            mipmap: true
            antialiasing: true
        }
        rotation: 180
        MouseArea {
            anchors.fill: parent
            onClicked: mediaController.previous()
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
            source: mediaController.isPlaying ? "qrc:/resource/pause.png" : "qrc:/resource/play.png"
            smooth: true
            mipmap: true
            antialiasing: true
        }

        MouseArea {
        anchors.fill: parent
        onClicked: mediaController.toggle()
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
            source: "qrc:/resource/next.png"
            smooth: true
            mipmap: true
            antialiasing: true
        }

        MouseArea {
            anchors.fill: parent
            onClicked: mediaController.next()
        }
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
        Rectangle {
                id: highlightCircleRepeat
                anchors.centerIn: parent
                width: parent.width * 1.2
                height: width
                radius: width / 2
                color: "lightgreen"
                opacity: root.repeatOn ? 0.3 : 0.0
                visible: opacity > 0
            }
        Image {
            id: img_RepeatButton
            anchors.fill: parent
            source: "qrc:/resource/repeat.png"
            smooth: true
            mipmap: true
            antialiasing: true
        }
        MouseArea {
            anchors.fill: parent
            onClicked: {
                        root.repeatOn = !root.repeatOn
                        mediaController.repeat(root.repeatOn)
            }
        }
    }
}
