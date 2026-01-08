#include "evdashboardcontroller.h"
#include <QRandomGenerator>
#include <QDebug>

/**
 * @brief Constructor initializes the EV dashboard with default values and starts simulation
 * 
 * Sets up initial vehicle state:
 * - Speed: 0 km/h (vehicle stopped)
 * - Battery: 65% charged
 * - Gear: Neutral (N)
 * - Various status indicators in safe/off state
 * 
 * Starts a timer that updates the simulated data every 500ms for realistic animations
 */
EVDashboardController::EVDashboardController(QObject *parent)
    : QObject(parent)
    , m_updateTimer(new QTimer(this))
    , m_currentSpeed(0.0)
    , m_batteryLevel(65)
    , m_isCharging(false)
    , m_batteryFill("#66ffa6")
    , m_remainingRange(120.0)
    , m_averageConsumption(168.0)
    , m_fullCapacity(35.5)
    , m_currentGear("N")
    , m_handbrakeWarning(true)
    , m_absWarning(false)
    , m_lowBeamOn(false)
    , m_highBeamOn(false)
    , m_seatbeltWarning(false)
    , m_batteryWarning(false)
    , m_coolantWarning(false)
    , m_targetSpeed(0.0)
    , m_simulationStep(0)
{
    // Connect timer to update slot - updates every 500ms for smooth animations
    connect(m_updateTimer, &QTimer::timeout, this, &EVDashboardController::updateSimulatedData);
    
    // Start the simulation timer
    m_updateTimer->start(500);
    
    qDebug() << "EVDashboardController initialized with simulation active";
}

/**
 * @brief Simulates realistic vehicle behavior with changing data
 * 
 * This method implements a simple simulation that cycles through different driving scenarios:
 * 
 * Steps 0-20: Vehicle starting up and accelerating
 * - Gear changes from N -> D
 * - Speed gradually increases
 * - Battery starts discharging
 * - Handbrake warning clears
 * - Lights turn on
 * 
 * Steps 20-40: Cruising at moderate speed
 * - Speed varies around 60 km/h
 * - Battery slowly discharges
 * - Range decreases
 * - May use B (brake mode) for regenerative braking
 * 
 * Steps 40-60: Slowing down and stopping
 * - Speed decreases to 0
 * - Gear changes through B -> N
 * - Charging begins when stopped
 * - Some warnings may activate
 * 
 * Steps 60+: Reset cycle
 */
void EVDashboardController::updateSimulatedData()
{
    m_simulationStep++;
    
    // === SPEED SIMULATION ===
    // Create realistic acceleration/deceleration patterns
    if (m_simulationStep < 20) {
        // Accelerating phase: 0 -> 60 km/h
        m_targetSpeed = m_simulationStep * 3.0; // Gradual acceleration
    } else if (m_simulationStep < 40) {
        // Cruising phase: maintain ~60 km/h with small variations
        m_targetSpeed = 60.0 + QRandomGenerator::global()->bounded(-5, 5);
    } else if (m_simulationStep < 60) {
        // Decelerating phase: 60 -> 0 km/h
        m_targetSpeed = 60.0 - (m_simulationStep - 40) * 3.0;
        if (m_targetSpeed < 0) m_targetSpeed = 0;
    } else {
        // Reset simulation cycle
        m_simulationStep = 0;
        m_targetSpeed = 0;
    }
    
    // Smooth speed transition (simulates realistic acceleration)
    if (m_currentSpeed < m_targetSpeed) {
        m_currentSpeed += 2.0; // Accelerate
    } else if (m_currentSpeed > m_targetSpeed) {
        m_currentSpeed -= 2.0; // Decelerate
    }
    
    // Clamp speed to valid range
    if (m_currentSpeed < 0) m_currentSpeed = 0;
    if (m_currentSpeed > 120) m_currentSpeed = 120;
    
    emit currentSpeedChanged();
    
    // === GEAR SIMULATION ===
    // Automatically shift gears based on speed and driving state
    // N = Neutral (stopped), D = Drive (moving forward), 
    // R = Reverse (not used in this simulation), B = Brake/regenerative mode
    // QString newGear = m_currentGear;
    
    // if (m_currentSpeed == 0 && m_simulationStep > 50) {
    //     newGear = "N"; // Neutral when stopped at end of cycle
    // } else if (m_currentSpeed == 0 && m_simulationStep < 10) {
    //     newGear = "N"; // Neutral at start
    // } else if (m_currentSpeed > 0 && m_simulationStep < 40) {
    //     newGear = "D"; // Drive when moving forward in acceleration/cruising phase
    // } else if (m_simulationStep >= 40 && m_currentSpeed > 10) {
    //     newGear = "B"; // Brake/regenerative mode when slowing down
    // } else if (m_currentSpeed <= 10 && m_currentSpeed > 0) {
    //     newGear = "N"; // Neutral when almost stopped
    // }
    
    // if (newGear != m_currentGear) {
    //     m_currentGear = newGear;
    //     emit currentGearChanged();
    // }
    
    // === BATTERY SIMULATION ===
    // Battery drains when driving, charges when stopped in neutral
    if (m_currentSpeed > 0) {
        // Discharge battery while driving (slower discharge at lower speeds)
        // In B (brake) mode, simulate regenerative braking with slower discharge
        int dischargeRate = (m_currentGear == "P") ? 6 : 4; // P mode discharges slower
        if (m_simulationStep % dischargeRate == 0 && m_batteryLevel > 0) {
            m_batteryLevel--;
            emit batteryLevelChanged();
        }
        m_isCharging = false;
    } else if (m_currentGear == "N" && m_simulationStep > 50) {
        // Charge battery when stopped in neutral
        if (m_batteryLevel < 100) {
            m_batteryLevel++;
            emit batteryLevelChanged();
        }
        m_isCharging = true;
    } else {
        m_isCharging = false;
    }
    
    emit isChargingChanged();
    
    // === BATTERY FILL COLOR UPDATE ===
    // Update battery bar fill color based on battery level
    // Critical: < 20% -> Red (#ff8a80)
    // Low: 20-49% -> Yellow (#fff176)
    // Normal: >= 50% -> Green (#66ffa6)
    QString newBatteryFill;
    if (m_batteryLevel < 20) {
        newBatteryFill = "#ff8a80";  // Red for critical battery
    } else if (m_batteryLevel < 50) {
        newBatteryFill = "#fff176";  // Yellow for low battery
    } else {
        newBatteryFill = "#66ffa6";  // Green for normal battery
    }
    
    // Only emit signal if color actually changed
    if (newBatteryFill != m_batteryFill) {
        m_batteryFill = newBatteryFill;
        emit batteryFillChanged();
    }
    
    // === DRIVING RANGE SIMULATION ===
    // Calculate remaining range based on battery level and average consumption
    // Formula: Range (km) = Battery (kWh) * 100 / Consumption (Wh/km)
    m_remainingRange = (m_fullCapacity * m_batteryLevel / 100.0) * 1000.0 / m_averageConsumption;
    emit remainingRangeChanged();
    
    // Simulate slight variations in consumption based on driving style
    if (m_currentSpeed > 60) {
        // Higher consumption at higher speeds
        m_averageConsumption = 180.0 + QRandomGenerator::global()->bounded(-5, 5);
    } else if (m_currentSpeed > 30) {
        // Moderate consumption
        m_averageConsumption = 168.0 + QRandomGenerator::global()->bounded(-3, 3);
    } else if (m_currentSpeed > 0) {
        // Lower consumption at low speeds
        m_averageConsumption = 150.0 + QRandomGenerator::global()->bounded(-5, 5);
    }
    emit averageConsumptionChanged();
    
    // === STATUS INDICATORS SIMULATION ===
    // Handbrake warning: ON when stopped in Neutral, OFF when driving
    bool newHandbrake = (m_currentGear == "N" && m_currentSpeed == 0);
    if (newHandbrake != m_handbrakeWarning) {
        m_handbrakeWarning = newHandbrake;
        emit handbrakeWarningChanged();
    }
    
    // Seatbelt warning: ON at start, OFF after a few seconds
    // if (m_simulationStep == 5 && m_seatbeltWarning) {
    //     m_seatbeltWarning = false;
    //     emit seatbeltWarningChanged();
    // } else if (m_simulationStep == 0) {
    //     m_seatbeltWarning = true;
    //     emit seatbeltWarningChanged();
    // }
    
    // Low beam lights: ON when driving, OFF when parked
    // bool newLowBeam = (m_currentSpeed > 0);
    // if (newLowBeam != m_lowBeamOn) {
    //     m_lowBeamOn = newLowBeam;
    //     emit lowBeamOnChanged();
    // }
    
    // High beam lights: ON at high speeds (simulating highway driving)
    // bool newHighBeam = (m_currentSpeed > 70);
    // if (newHighBeam != m_highBeamOn) {
    //     m_highBeamOn = newHighBeam;
    //     emit highBeamOnChanged();
    // }
    
    // Battery warning: ON when battery is critically low (< 15%)
    bool newBatteryWarning = (m_batteryLevel < 15);
    if (newBatteryWarning != m_batteryWarning) {
        m_batteryWarning = newBatteryWarning;
        emit batteryWarningChanged();
    }
    
    // ABS warning: Randomly activate during hard braking (simulated)
    if (m_currentSpeed > m_targetSpeed + 10) {
        // Hard braking detected
        if (!m_absWarning) {
            m_absWarning = true;
            emit absWarningChanged();
        }
    } else {
        if (m_absWarning) {
            m_absWarning = false;
            emit absWarningChanged();
        }
    }
    
    // Coolant warning: Randomly activate (rare event simulation)
    // if (m_simulationStep % 100 == 50) {
    //     m_coolantWarning = !m_coolantWarning;
    //     emit coolantWarningChanged();
    // }
}

// ============================================================================
// PERFORMANCE OPTIMIZATION: Icon Helper Methods
// ============================================================================
// These methods offload QML logic to C++ for better performance on embedded hardware
// Benefits:
// - Compiled C++ code executes faster than interpreted QML
// - Reduces QML property binding overhead
// - Minimizes memory allocations in QML engine
// - Improves frame rate on low-power processors
// ============================================================================

/**
 * @brief Get icon source path for status indicator
 * 
 * Maps status indicator index to corresponding grayscale icon resource path.
 * Index mapping:
 * 0 = Handbrake warning
 * 1 = ABS warning
 * 2 = Low beam lights
 * 3 = High beam lights
 * 4 = Seatbelt warning
 * 5 = Battery warning
 * 6 = Coolant warning
 * 
 * PERFORMANCE: Static string return is faster than QML switch statements
 */
QString EVDashboardController::getIconSource(int index) const
{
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

/**
 * @brief Get icon overlay color when enabled
 * 
 * Returns the appropriate color code for each status indicator type:
 * - Red (#ff5555): Critical warnings (handbrake, seatbelt, battery, coolant)
 * - Amber (#ffaa00): ABS system warning
 * - Green (#37e666): Low beam lights
 * - Blue (#3399ff): High beam lights
 * 
 * PERFORMANCE: Direct string return avoids QML string concatenation overhead
 */
QString EVDashboardController::getIconColor(int index) const
{
    switch (index) {
        case 0: return "#ff5555"; // Red for handbrake warning
        case 1: return "#ffaa00"; // Amber for ABS warning
        case 2: return "#37e666"; // Green for low beam
        case 3: return "#37e666";
        case 4: return "#ff5555"; // Red for seatbelt warning
        case 5: return "#ff5555"; // Red for battery warning
        case 6: return "#ff5555"; // Red for coolant warning
        default: return "#808080"; // Gray fallback
    }
}

/**
 * @brief Get icon opacity based on enabled state
 * 
 * Returns 1.0 (full opacity) when icon is enabled, 0.3 (dimmed) when disabled.
 * This creates the visual effect of gray icons when disabled.
 * 
 * PERFORMANCE: C++ boolean evaluation is faster than QML ternary operators
 */
qreal EVDashboardController::getIconOpacity(int index) const
{
    return isIconEnabled(index) ? 1.0 : 0.3;
}

/**
 * @brief Check if status indicator icon is enabled
 * 
 * Maps each index to its corresponding status indicator boolean property.
 * 
 * PERFORMANCE: Direct boolean return eliminates QML property access overhead
 */
bool EVDashboardController::isIconEnabled(int index) const
{
    switch (index) {
        case 0: return m_handbrakeWarning;
        case 1: return m_absWarning;
        case 2: return m_lowBeamOn;
        case 3: return m_highBeamOn;
        case 4: return m_seatbeltWarning;
        case 5: return m_batteryWarning;
        case 6: return m_coolantWarning;
        default: return false;
    }
}

/**
 * @brief Check if circle highlight should be shown
 * 
 * Circle highlights are only shown for beam light icons (index 2 and 3)
 * when they are enabled. This provides visual emphasis for lighting controls.
 * 
 * PERFORMANCE: Simple boolean logic in C++ is more efficient than QML conditionals
 */
bool EVDashboardController::showCircleHighlight(int index) const
{
    // Circle highlight only for lowbeam (2) and highbeam (3) when active
    if (index == 2) return m_lowBeamOn;
    if (index == 3) return m_highBeamOn;
    return false;
}

/**
 * @brief Get circle highlight fill color
 * 
 * Returns semi-transparent color for circle background:
 * - Low beam (index 2): Semi-transparent green (#1a37e666)
 * - High beam (index 3): Semi-transparent blue (#1a3399ff)
 * 
 * PERFORMANCE: Precomputed colors avoid runtime color calculations in QML
 */
QString EVDashboardController::getCircleColor(int index) const
{
    if (index == 2) return "#1a37e666"; // Semi-transparent green for lowbeam
    if (index == 3) return "#1a37e666";
    return "transparent";
}

/**
 * @brief Get circle highlight border color
 * 
 * Returns solid color for circle border:
 * - Low beam (index 2): Green (#37e666)
 * - High beam (index 3): Blue (#3399ff)
 * 
 * PERFORMANCE: Static string return is faster than QML color evaluation
 */
QString EVDashboardController::getCircleBorderColor(int index) const
{
    if (index == 2) return "#37e666"; // Green border for lowbeam
    if (index == 3) return "#37e666";
    return "transparent";
}

void EVDashboardController::setSeatbeltWarning(bool warning) {
    updateSeatbeltWarning(warning);
}

void EVDashboardController::setLowBeamOn(bool isOn)
{
    updateLowBeam(isOn);
}

void EVDashboardController::setHighBeamOn(bool isOn)
{
    updateHighBeam(isOn);
}

void EVDashboardController::setCoolantWarning(bool isError)
{
    updateCoolantError(isError);
}

void EVDashboardController::setCurrentGear(const QString &gear)
{
    updateCurrentGear(gear);
}

void EVDashboardController::updateSeatbeltWarning(bool isOn) {
    if (m_seatbeltWarning != isOn) {
        m_seatbeltWarning = isOn;
        emit seatbeltWarningChanged();
    }
}

void EVDashboardController::updateLowBeam(bool isOn) {
    if (m_lowBeamOn != isOn) {
        m_lowBeamOn = isOn;
        emit lowBeamOnChanged();
    }
}

void EVDashboardController::updateHighBeam(bool isOn) {
    if (m_highBeamOn != isOn) {
        m_highBeamOn = isOn;
        emit highBeamOnChanged();
    }
}

void EVDashboardController::updateCoolantError(bool isError) {
    if (m_coolantWarning != isError) {
        m_coolantWarning = isError;
        emit coolantWarningChanged();
    }
}

void EVDashboardController::updateCurrentGear(const QString &gear) {
    if (m_currentGear != gear) {
        m_currentGear = gear;
        emit currentGearChanged();
    }
}

void EVDashboardController::updateBatteryLevel(int soc)
{
    int newSoc = qBound(0, soc, 100);
    if (m_batteryLevel != newSoc) {
        m_batteryLevel = newSoc;

        QString newBatteryFill;
        if (m_batteryLevel < 20) {
            newBatteryFill = "#ff8a80";
        } else if (m_batteryLevel < 50) {
            newBatteryFill = "#fff176";
        } else {
            newBatteryFill = "#66ffa6";
        }

        if (newBatteryFill != m_batteryFill) {
            m_batteryFill = newBatteryFill;
            emit batteryFillChanged();
        }

        emit batteryLevelChanged();
    }
}
