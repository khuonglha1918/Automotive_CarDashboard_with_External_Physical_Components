import QtQuick 6.8

Item {

    id: root
    width: parent.width
    height: parent.height
    property real spacing: Math.min(height, width) / 25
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
        width: parent.width * 0.8
        height: parent.width * 0.0375 //30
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
        spacing: root.spacing*2
        anchors.top: batteryBarBackground.bottom
        anchors.topMargin: root.spacing / 2
        anchors.left: batteryBarBackground.left

        Rectangle {
            id: rect_ChargingStatus
            width: root.height * 0.05
            height: width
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
            spacing: root.spacing*0.045

            Text {
                textFormat: Text.RichText
                text: "<span style='font-size:" + (root.height * 0.04) + "px;'>120</span> <span style='font-size:" + (root.height * 0.01875) + "px;'>km</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Remaining"
                font.pixelSize: root.height * 0.01875
                color: "#AAAAAA"
            }
        }

        // === Average Wh/km ===
        Column {
            spacing: root.spacing*0.045

            Text {
                textFormat: Text.RichText
                text: "<span style='font-size:" + (root.height * 0.04) + "px;'>168</span> <span style='font-size:" + (root.height * 0.01875) + "px;'>Wh/km</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Average"
                font.pixelSize: root.height * 0.01875
                color: "#AAAAAA"
            }
        }

        // === Full Capacity ===
        Column {
            spacing: root.spacing*0.045

            Text {
                textFormat: Text.RichText
                text: "<span style='font-size:" + (root.height * 0.04) + "px;'>35.5</span> <span style='font-size:" + (root.height * 0.01875) + "px;'>kWh</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Full capacity"
                font.pixelSize: root.height * 0.01875
                color: "#AAAAAA"
            }
        }
    }

    Rectangle {
        id: rect_CarSpeed
        anchors.top: row_StatusDisplay.bottom
        anchors.topMargin: parent.height * 0.0625 //50
        anchors.left: parent.left
        height: root.height / 3.25
        width: height
        color: "#17161b"
        radius: 0
        topRightRadius: root.radius
        bottomRightRadius: root.radius

        Column {
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.topMargin: root.spacing/2
            anchors.bottomMargin: root.spacing/2
            anchors.left: parent.left
            anchors.leftMargin: root.spacing/1.5
            spacing: root.spacing

            Text {
                text: "Speed"
                font.pixelSize: root.height * 0.025 //15
                color: "white"
                font.bold: true
            }

            Text {
                text: "35.5"
                font.pixelSize: root.height * 0.1 //60
                color: "white"
                font.bold: true
            }

            Text {
                text: "km/h"
                font.pixelSize: root.height * 0.025 //15
                color: "white"
            }
        }

    }

    Rectangle {
        id: rect_CarStatus
        anchors.top: row_StatusDisplay.bottom
        anchors.topMargin: parent.height * 0.06 //50
        anchors.left: rect_CarSpeed.right
        height: root.height / 3.25
        width: rect_CarSpeed.height
        color: "transparent"

        Text {
            anchors.top: rect_CarStatus.top
            anchors.topMargin: root.spacing/2
            id: txt_StatusTitle
            text: "Status"
            anchors.left: parent.left
            anchors.leftMargin: root.spacing/2
            color: "white"
            font.bold: true
            font.pixelSize: root.height * 0.025 //20
        }

        Grid {
            columns: 4
            spacing: root.spacing*1.5
            anchors.top: txt_StatusTitle.bottom
            anchors.topMargin: root.spacing
            anchors.left: parent.left
            anchors.leftMargin: root.spacing/2

            Repeater {
                model: 7

                delegate: Item {
                    width: root.spacing*2
                    height: root.spacing*2

                    Image {
                        id: iconImage
                        anchors.centerIn: parent
                        width: root.spacing*1.5
                        height: root.spacing*1.5
                        fillMode: Image.PreserveAspectFit

                        source: {
                            switch (index) {
                                case 0: return "qrc:/resource/hand_warning_light.png";
                                case 1: return "qrc:/resource/abs_light.png";
                                case 2: return "qrc:/resource/lowbeam_light.png";
                                case 3: return "qrc:/resource/highbeamlight.png";
                                case 4: return "qrc:/resource/seatbell_light.png";
                                case 5: return "qrc:/resource/car-battery_light.png";
                                case 6: return "qrc:/resource/coolant_error_light.png";
                                default: return "";
                            }
                        }
                    }
                }
            }

        }

    }

    Rectangle {
        id: rect_gear
        anchors.top: rect_CarSpeed.bottom
        anchors.topMargin: root.spacing
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#17161b"
        radius: 20
        height: parent.height * 0.075 // 60
        width: parent.width - 100

        Row {
            spacing: 0
            anchors.centerIn: parent

            Repeater {
                        model: ["N", "D", "R", "B"]  // 4 chữ cái

                        delegate: Rectangle {
                            width: rect_gear.width / 4
                            height: rect_gear.height
                            color: "transparent"

                            Text {
                                text: modelData
                                anchors.centerIn: parent
                                color: "white"
                                font.pixelSize: root.height*0.0375
                                font.bold: true
                            }
                        }
            }
        }

    }


}
