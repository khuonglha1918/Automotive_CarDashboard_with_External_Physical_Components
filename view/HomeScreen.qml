import QtQuick 6.8
import Qt5Compat.GraphicalEffects

/**
 * EV Dashboard Home Screen
 * 
 * This component displays a comprehensive electric vehicle dashboard with real-time data.
 * It shows vehicle status including speed, battery level, driving information, gear position,
 * and various warning/status indicators.
 * 
 * Data is provided by the evDashboard controller (EVDashboardController) which simulates
 * realistic vehicle behavior with changing values over time.
 */
Item {

    id: root
    width: parent.width
    height: parent.height
    
    // Layout properties
    property real spacing: Math.min(height, width) / 25
    
    // Default values (used as fallback if controller is not available)
    property string carName: "Honda e"
    property int radius: 50

    // ===========================
    // BACKGROUND
    // ===========================
    Rectangle {
        id: rect_Background
        anchors.fill: parent
        color: "#35363f"
        radius: root.radius
    }

    // ===========================
    // CAR IMAGE SECTION
    // Displays the vehicle image at the top of the dashboard
    // ===========================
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
            mipmap: true
            antialiasing: true
            width: parent.width * 2
            height: parent.height * 2
            clip: true
        }

    }

    // ===========================
    // CAR NAME LABEL
    // Shows the vehicle model name below the car image
    // ===========================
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

    // ===========================
    // BATTERY LEVEL BAR
    // Visual indicator showing current battery percentage
    // Color changes based on battery level:
    // - Red (#ff8a80): < 20% (critical)
    // - Yellow (#fff176): 20-49% (low)
    // - Green (#66ffa6): >= 50% (normal)
    // ===========================
    Rectangle {
        id: batteryBarBackground
        width: parent.width * 0.8
        height: parent.width * 0.0375 // 30px equivalent
        radius: 15
        color: "#4a4a4a"
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: rect_CarName.bottom
        anchors.topMargin: root.spacing / 2

        // Battery fill - width changes based on battery level
        Rectangle {
            id: batteryBarFill
            height: parent.height
            // Dynamic width based on battery percentage from controller
            width: parent.width * evDashboard.batteryLevel / 100
            radius: 15
            // Color determined by C++ logic based on battery level
            color: evDashboard.batteryFill
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            
            // Smooth animation when battery level changes
            Behavior on width {
                NumberAnimation { duration: 300; easing.type: Easing.InOutQuad }
            }
        }

        // Battery percentage text overlay
        Text {
            text: evDashboard.batteryLevel + "%"
            anchors.centerIn: parent
            color: "white"
            font.bold: true
        }
    }

    // ===========================
    // DRIVING INFORMATION ROW
    // Displays key driving metrics in a horizontal layout:
    // 1. Charging status icon
    // 2. Remaining range (km)
    // 3. Average consumption (Wh/km)
    // 4. Full battery capacity (kWh)
    // ===========================
    Row {
        id: row_StatusDisplay
        spacing: root.spacing*2
        anchors.top: batteryBarBackground.bottom
        anchors.topMargin: root.spacing / 2
        anchors.left: batteryBarBackground.left

        // Charging/Fuel status icon
        Rectangle {
            id: rect_ChargingStatus
            width: root.height * 0.05
            height: width
            radius: width / 2
            color: "transparent"

            Image {
                id: img_StatusCharging
                anchors.centerIn: parent.Center
                // Icon changes based on charging status from controller
                source: evDashboard.isCharging ? "qrc:/resource/fuel1.png" : "qrc:/resource/fuel2.png"
                fillMode: Image.PreserveAspectFit
                width: parent.width
                height: parent.height
                smooth: true
                mipmap: true
                antialiasing: true
            }
        }

        // Remaining range display
        Column {
            spacing: root.spacing*0.045

            Text {
                textFormat: Text.RichText
                // Dynamic value from controller
                text: "<span style='font-size:" + (root.height * 0.04) + "px;'>" + 
                      Math.round(evDashboard.remainingRange) + 
                      "</span> <span style='font-size:" + (root.height * 0.01875) + "px;'>km</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Remaining"
                font.pixelSize: root.height * 0.01875
                color: "#AAAAAA"
            }
        }

        // Average consumption display
        Column {
            spacing: root.spacing*0.045

            Text {
                textFormat: Text.RichText
                // Dynamic value from controller
                text: "<span style='font-size:" + (root.height * 0.04) + "px;'>" + 
                      Math.round(evDashboard.averageConsumption) + 
                      "</span> <span style='font-size:" + (root.height * 0.01875) + "px;'>Wh/km</span>"
                color: "white"
                font.bold: true
            }

            Text {
                text: "Average"
                font.pixelSize: root.height * 0.01875
                color: "#AAAAAA"
            }
        }

        // Full battery capacity display
        Column {
            spacing: root.spacing*0.045

            Text {
                textFormat: Text.RichText
                // Dynamic value from controller (fixed capacity in this case)
                text: "<span style='font-size:" + (root.height * 0.04) + "px;'>" + 
                      evDashboard.fullCapacity.toFixed(1) + 
                      "</span> <span style='font-size:" + (root.height * 0.01875) + "px;'>kWh</span>"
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

    // ===========================
    // SPEED DISPLAY PANEL
    // Large, prominent display of current vehicle speed
    // Positioned on the left side in a rounded rectangle
    // ===========================
    Rectangle {
        id: rect_CarSpeed
        anchors.top: row_StatusDisplay.bottom
        anchors.topMargin: parent.height * 0.0625 // 50px equivalent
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
                font.pixelSize: root.height * 0.025
                color: "white"
                font.bold: true
            }

            // Large speed number - updates from controller
            Text {
                text: evDashboard.currentSpeed.toFixed(1)
                font.pixelSize: root.height * 0.1
                color: "white"
                font.bold: true
            }

            Text {
                text: "km/h"
                font.pixelSize: root.height * 0.025
                color: "white"
            }
        }

    }

    // ===========================
    // STATUS INDICATORS PANEL
    // Grid of warning lights and status icons
    // OPTIMIZED FOR EMBEDDED LOW POWER HARDWARE:
    // - Uses grayscale base icons with ColorOverlay for efficiency
    // - Reduces memory by using single icon with color overlay vs multiple colored icons
    // - Minimizes GPU operations with cached color properties
    // 
    // Each icon represents a different vehicle system:
    // - Handbrake warning (Red when active)
    // - ABS system (Amber when active)
    // - Low beam lights (White/Green when active, circle highlight)
    // - High beam lights (Blue when active, circle highlight)
    // - Seatbelt warning (Red when active)
    // - Battery system (Red when active)
    // - Coolant temperature (Red when active)
    // 
    // Icons are gray initially and use color overlay when enabled
    // ===========================
    Rectangle {
        id: rect_CarStatus
        anchors.top: row_StatusDisplay.bottom
        anchors.topMargin: parent.height * 0.06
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
            font.pixelSize: root.height * 0.025
        }

        // Grid layout for status icons (4 columns)
        Grid {
            columns: 4
            spacing: root.spacing*1.5
            anchors.top: txt_StatusTitle.bottom
            anchors.topMargin: root.spacing
            anchors.left: parent.left
            anchors.leftMargin: root.spacing/2

            // Status icon repeater - creates 7 status indicators
            Repeater {
                model: 7

                delegate: Item {
                    width: root.spacing*2
                    height: root.spacing*2

                    // Circle highlight - shown for light icons (lowbeam, highbeam) when enabled
                    // Optimized: Only renders when needed to save GPU cycles
                    Rectangle {
                        id: highlightCircle
                        anchors.centerIn: parent
                        width: root.spacing*2.5
                        height: root.spacing*2.5
                        radius: width/2
                        // Show circle for lowbeam (index 2) and highbeam (index 3) when active
                        visible: {
                            if (index === 2) return evDashboard.lowBeamOn;
                            if (index === 3) return evDashboard.highBeamOn;
                            return false;
                        }
                        // Color varies by icon type
                        color: {
                            if (index === 2) return "#1a37e666"; // Semi-transparent green for lowbeam
                            if (index === 3) return "#1a3399ff"; // Semi-transparent blue for highbeam
                            return "transparent";
                        }
                        border.color: {
                            if (index === 2) return "#37e666"; // Green border for lowbeam
                            if (index === 3) return "#3399ff"; // Blue border for highbeam
                            return "transparent";
                        }
                        border.width: 3
                        
                        // Smooth fade in/out for embedded performance
                        Behavior on opacity {
                            NumberAnimation { duration: 200; easing.type: Easing.InOutQuad }
                        }
                    }

                    // Base grayscale icon image
                    // PERFORMANCE: Using grayscale base reduces memory footprint
                    Image {
                        id: iconImage
                        anchors.centerIn: parent
                        width: root.spacing*1.5
                        height: root.spacing*1.5
                        fillMode: Image.PreserveAspectFit
                        smooth: true
                        mipmap: true
                        antialiasing: true
                        // OPTIMIZATION: Cache images to reduce load time
                        cache: true

                        // Map each index to corresponding grayscale icon
                        // Using _light suffix for grayscale versions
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
                        
                        // Control visibility based on controller state
                        // OPTIMIZATION: Always render but control opacity to avoid layout recalculations
                        visible: true
                        
                        // Gray when disabled, colored when enabled
                        // PERFORMANCE: Opacity changes are GPU-accelerated
                        opacity: {
                            switch (index) {
                                case 0: return evDashboard.handbrakeWarning ? 1.0 : 0.3;
                                case 1: return evDashboard.absWarning ? 1.0 : 0.3;
                                case 2: return evDashboard.lowBeamOn ? 1.0 : 0.3;
                                case 3: return evDashboard.highBeamOn ? 1.0 : 0.3;
                                case 4: return evDashboard.seatbeltWarning ? 1.0 : 0.3;
                                case 5: return evDashboard.batteryWarning ? 1.0 : 0.3;
                                case 6: return evDashboard.coolantWarning ? 1.0 : 0.3;
                                default: return 0.3;
                            }
                        }
                        
                        // Smooth opacity transition - optimized for embedded
                        Behavior on opacity {
                            NumberAnimation { duration: 200; easing.type: Easing.InOutQuad }
                        }
                    }

                    // Color overlay applied to icon when enabled
                    // OPTIMIZATION: ColorOverlay is more efficient than multiple colored icon files
                    // Memory savings: 1 grayscale image + overlay vs 7+ colored images
                    ColorOverlay {
                        anchors.fill: iconImage
                        source: iconImage
                        // PERFORMANCE: Only process overlay when icon is enabled
                        visible: {
                            switch (index) {
                                case 0: return evDashboard.handbrakeWarning;
                                case 1: return evDashboard.absWarning;
                                case 2: return evDashboard.lowBeamOn;
                                case 3: return evDashboard.highBeamOn;
                                case 4: return evDashboard.seatbeltWarning;
                                case 5: return evDashboard.batteryWarning;
                                case 6: return evDashboard.coolantWarning;
                                default: return false;
                            }
                        }
                        // Color mapping for each icon type when enabled
                        // Red: Critical warnings (handbrake, seatbelt, battery, coolant)
                        // Amber: ABS warning
                        // Green: Low beam lights
                        // Blue: High beam lights
                        color: {
                            switch (index) {
                                case 0: return "#ff5555"; // Red for handbrake warning
                                case 1: return "#ffaa00"; // Amber for ABS warning
                                case 2: return "#37e666"; // Green for low beam
                                case 3: return "#3399ff"; // Blue for high beam
                                case 4: return "#ff5555"; // Red for seatbelt warning
                                case 5: return "#ff5555"; // Red for battery warning
                                case 6: return "#ff5555"; // Red for coolant warning
                                default: return "#808080"; // Gray fallback
                            }
                        }
                        // OPTIMIZATION: Cached for better performance on low-power hardware
                        cached: true
                        
                        // Smooth color transition
                        Behavior on opacity {
                            NumberAnimation { duration: 200; easing.type: Easing.InOutQuad }
                        }
                    }
                }
            }
        }
    }

    // ===========================
    // GEAR SELECTOR DISPLAY
    // Shows available gears (N, D, R, B) with current gear highlighted
    // N = Neutral, D = Drive, R = Reverse, B = Brake/Low gear
    // Current gear from controller is highlighted with a colored background
    // ===========================
    Rectangle {
        id: rect_gear
        anchors.top: rect_CarSpeed.bottom
        anchors.topMargin: root.spacing
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#17161b"
        radius: 20
        height: parent.height * 0.075
        width: parent.width - 100

        Row {
            spacing: 0
            anchors.centerIn: parent

            // Create gear selector buttons
            Repeater {
                model: ["N", "D", "R", "B"]

                delegate: Rectangle {
                    width: rect_gear.width / 4
                    height: rect_gear.height
                    // Highlight current gear with green background
                    color: (modelData === evDashboard.currentGear) ? "#4CAF50" : "transparent"
                    radius: 10
                    
                    // Smooth color transition when gear changes
                    Behavior on color {
                        ColorAnimation { duration: 300 }
                    }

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
