import QtQuick 2.15

Item {

    id: root
    width: 600
    height: 800
    property real spacing: root.height/20
    property string carName: "Honda e"
    property int radius: 50
    property int batteryLevel: 65
    property bool isCharging: true




    Rectangle {
        id: rect_Background
        anchors.fill: parent
        color: "#35363f"
        radius: root.radius
    }

    Rectangle {
        id: rect_CarImage
        height: root.height / 3.5
        width: root.width
        color: "transparent"
        anchors {
            top: root.top
            left: root.left
            right: root.right
        }

        Image {
            id: img_CarImage
            anchors.centerIn: parent
            source: "qrc:/resource/hondae-removebg.png"
            fillMode: Image.PreserveAspectFit
            smooth: true
            width: parent.width * 2
            height: parent.height * 2
            clip: true
        }

    }

    Rectangle {
        id: rect_CarName
        height: root.height / 20
        width: root.width
        color: "transparent"
        anchors {
            top: rect_CarImage.bottom
            left: root.left
            right: root.right
        }

        Text {
            id: txt_CarName
            anchors.centerIn: parent
            text: root.carName
            font.pixelSize: 20
            color: "white"
        }
    }

    Rectangle {
        id: batteryBarBackground
        width: root.width * 0.8
        height: 30
        radius: 15
        color: "#4a4a4a"
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: rect_CarName.bottom
        anchors.topMargin: root.spacing / 2

        Rectangle {
            id: batteryBarFill
            height: parent.height
            width: parent.width * batteryLevel / 100
            radius: 15
            color: batteryLevel < 20 ? "#ff8a80" : (batteryLevel < 50 ? "#fff176" : "#66ffa6")
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
        }

        Text {
            text: batteryLevel + "%"
            anchors.centerIn: parent
            color: "white"
            font.bold: true
        }
    }



    Row {
        id: row_StatusDisplay
        spacing: root.spacing*1.5
        anchors.top: batteryBarBackground.bottom
        anchors.topMargin: root.spacing / 2
        anchors.left: batteryBarBackground.left

        Rectangle {
            id: rect_ChargingStatus
            width: 40
            height: 40
            radius: width / 2
            color: "transparent"
            anchors.top: batteryBarBackground.bottom
            anchors.topMargin: root.spacing / 2
            anchors.left: batteryBarBackground.left

            Image {
                id: img_StatusCharging
                anchors.centerIn: parent.Center
                source: isCharging ? "qrc:/resource/fuel1.png" : "qrc:/resource/fuel2.png"
                fillMode: Image.PreserveAspectFit
                width: parent.width
                height: parent.height
                smooth: true
            }
        }


        // === Km Remaining ===
        Column {
            spacing: 2

            Text {
                textFormat: Text.RichText
                text: "<span style='font-size:20px;'>120</span> <span style='font-size:15px;'>km</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Remaining"
                font.pixelSize: 15
                color: "#AAAAAA"
            }
        }

        // === Average Wh/km ===
        Column {
            spacing: 2

            Text {
                textFormat: Text.RichText
                text: "<span style='font-size:20px;'>168</span> <span style='font-size:15px;'>Wh/km</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Average"
                font.pixelSize: 15
                color: "#AAAAAA"
            }
        }

        // === Full Capacity ===
        Column {
            spacing: 2

            Text {
                textFormat: Text.RichText
                text: "<span style='font-size:20px;'>35.5</span> <span style='font-size:15px;'>kWh</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Full capacity"
                font.pixelSize: 15
                color: "#AAAAAA"
            }
        }
    }


}
